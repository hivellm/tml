//! PackageRegistry implementation.
//!
//! Walks up from CWD looking for a `tml.toml` with a `[workspace]` section,
//! then for each member loads `<member>/tml.toml` via the existing
//! `SimpleTomlParser` and records `{name → {root, src, deps}}`.
//!
//! On first call `ensure_loaded()` runs once via `std::call_once`. Failure
//! to find a workspace (no `[workspace]` anywhere up to the filesystem root)
//! is non-fatal — the registry stays empty and callers fall back to whatever
//! default behavior they had. This keeps `tml check file.tml` working from
//! arbitrary directories.

#include "package/package_registry.hpp"

#include "cli/builder/build_config.hpp"

#include <fstream>
#include <iostream>
#include <sstream>

namespace fs = std::filesystem;

namespace tml::pkg {

PackageRegistry& PackageRegistry::instance() {
    static PackageRegistry reg;
    return reg;
}

void PackageRegistry::reload_locked() {
    packages_.clear();
    workspace_root_.clear();
    load_error_.clear();
    load_impl();
    loaded_ = true;
}

void PackageRegistry::reload() {
    std::lock_guard<std::mutex> lock(load_mutex_);
    reload_locked();
}

std::string PackageRegistry::manifest_error() {
    std::lock_guard<std::mutex> lock(load_mutex_);
    if (!loaded_ || !load_error_.empty()) {
        reload_locked();
    }
    // The caller reports it; the lazy path must not print it a second time.
    reported_error_ = load_error_;
    return load_error_;
}

std::unique_lock<std::mutex> PackageRegistry::lock_loaded() const {
    std::unique_lock<std::mutex> lock(load_mutex_);
    // While an error is recorded the manifests are read again on every use, so a
    // repaired file is picked up by a long-lived process and a broken one is never
    // silent: the error is printed whenever it is new (callers that do not ask for
    // manifest_error() would otherwise see an empty registry without a word).
    if (!loaded_ || !load_error_.empty()) {
        auto* self = const_cast<PackageRegistry*>(this);
        self->reload_locked();
        if (!load_error_.empty() && load_error_ != reported_error_) {
            std::cerr << load_error_ << "\n";
            self->reported_error_ = load_error_;
        }
    }
    return lock;
}

// Find the nearest ancestor of `start` that contains a `tml.toml` with a
// `[workspace]` section. Returns empty path when there is none. A manifest
// that exists but cannot be opened is reported in `error` (formatted) and
// ends the search.
static fs::path find_workspace_root(const fs::path& start, std::string& error) {
    std::error_code ec;
    fs::path cur = fs::absolute(start, ec);
    if (ec) {
        return {};
    }

    for (int depth = 0; depth < 16; ++depth) {
        fs::path candidate = cur / "tml.toml";
        if (fs::exists(candidate, ec) && !ec) {
            std::ifstream in(candidate);
            if (!in) {
                error = cli::ManifestError{candidate, 0, 0, "cannot open file"}.format();
                return {};
            }
            std::stringstream ss;
            ss << in.rdbuf();
            std::string content = ss.str();
            // Cheap textual check before parsing: must contain [workspace]
            if (content.find("[workspace]") != std::string::npos) {
                return cur;
            }
        }

        fs::path parent = cur.parent_path();
        if (parent == cur || parent.empty()) {
            break;
        }
        cur = parent;
    }
    return {};
}

void PackageRegistry::load_impl() {
    std::error_code cwd_ec;
    fs::path cwd = fs::current_path(cwd_ec);
    if (cwd_ec) {
        return; // no usable working directory: no workspace
    }
    fs::path ws_root = find_workspace_root(cwd, load_error_);
    if (ws_root.empty()) {
        return; // no workspace (or an unopenable manifest, see load_error_)
    }
    workspace_root_ = ws_root;

    auto root_result = cli::Manifest::read(ws_root / "tml.toml");
    if (root_result.error) {
        load_error_ = root_result.error->format();
        workspace_root_.clear();
        return;
    }
    auto& root_manifest = root_result.manifest;
    if (!root_manifest || !root_manifest->workspace.is_workspace()) {
        return;
    }

    for (const auto& member_rel : root_manifest->workspace.members) {
        fs::path member_dir = ws_root / member_rel;
        std::error_code ec;
        if (!fs::exists(member_dir, ec) || ec) {
            std::cerr << "[package] warning: workspace member directory missing: "
                      << member_dir.string() << "\n";
            continue;
        }

        fs::path member_manifest = member_dir / "tml.toml";
        if (!fs::exists(member_manifest, ec) || ec) {
            std::cerr << "[package] warning: workspace member has no tml.toml: "
                      << member_dir.string() << "\n";
            continue;
        }

        auto mem_result = cli::Manifest::read(member_manifest);
        if (mem_result.error) {
            load_error_ = mem_result.error->format();
            packages_.clear();
            workspace_root_.clear();
            return;
        }
        auto& mem = mem_result.manifest;
        if (!mem) {
            continue; // the file vanished between the exists() check and the read
        }

        if (mem->package.name.empty()) {
            std::cerr << "[package] warning: " << member_manifest.string()
                      << " has no [package].name\n";
            continue;
        }

        PackageInfo info;
        info.name = mem->package.name;
        info.root_dir = fs::canonical(member_dir, ec);
        if (ec) {
            info.root_dir = member_dir;
        }
        info.src_dir = info.root_dir / "src";

        for (const auto& [dep_name, _dep] : mem->dependencies) {
            info.dependencies.push_back(dep_name);
        }

        packages_.emplace(info.name, std::move(info));
    }
}

std::optional<PackageLookup>
PackageRegistry::lookup_for_module(const std::string& module_path) const {
    auto lock = lock_loaded(); // held while packages_ is read
    if (packages_.empty()) {
        return std::nullopt;
    }

    // Find `::` separator. If absent, the whole path is the package name.
    auto sep = module_path.find("::");
    std::string head = (sep == std::string::npos) ? module_path : module_path.substr(0, sep);

    auto it = packages_.find(head);
    if (it == packages_.end()) {
        return std::nullopt;
    }

    PackageLookup result;
    result.package = &it->second;
    result.rest = (sep == std::string::npos) ? std::string{} : module_path.substr(sep + 2);
    return result;
}

bool PackageRegistry::is_package_module(const std::string& module_path) const {
    return lookup_for_module(module_path).has_value();
}

const PackageInfo* PackageRegistry::get(const std::string& name) const {
    auto lock = lock_loaded(); // held while packages_ is read
    auto it = packages_.find(name);
    return (it == packages_.end()) ? nullptr : &it->second;
}

} // namespace tml::pkg
