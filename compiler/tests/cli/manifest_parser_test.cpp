// Tests for tml.toml manifest parsing: comment handling in SimpleTomlParser.
// Covers: builder/build_config.cpp (SimpleTomlParser::skip_comment and its callers)
//
// Regression: the old reader tolerated one comment line between keys or before
// the next section header, and two comment lines directly after a section
// header. It failed ("Expected '=' after key") from two comment lines between
// keys and from three directly after a header, which left the workspace
// undiscovered without any message.

#include "cli/builder/build_config.hpp"

#include <gtest/gtest.h>
#include <optional>
#include <string>
#include <vector>

using tml::cli::Manifest;
using tml::cli::SimpleTomlParser;

namespace {

/// Parses `text` and returns the manifest (nullopt on failure).
std::optional<Manifest> parse_text(const std::string& text) {
    SimpleTomlParser parser(text);
    return parser.parse();
}

/// Converts every LF in `text` to CRLF.
std::string to_crlf(const std::string& text) {
    std::string out;
    out.reserve(text.size() + text.size() / 16);
    for (char c : text) {
        if (c == '\n')
            out += '\r';
        out += c;
    }
    return out;
}

} // namespace

// ============================================================================
// Root tml.toml as shipped in the repository (CRLF line endings)
// ============================================================================

TEST(ManifestParserTest, OriginalRootManifestFormatting) {
    const std::string text =
        "# TML Project Configuration\r\n"
        "\r\n"
        "[package]\r\n"
        "name = \"tml\"\r\n"
        "version = \"0.1.0\"\r\n"
        "edition = \"2025\"\r\n"
        "\r\n"
        "# NOTE: \"compiler-tml\" is temporarily removed from workspace members: it is\r\n"
        "# frozen during era0 stabilization and must not be mapped by tests, docs,\r\n"
        "# coverage, or package discovery. Re-add it when self-hosting work resumes.\r\n"
        "# (Do NOT put this comment inside the array \xE2\x80\x94 SimpleTomlParser does not\r\n"
        "# handle comments within arrays.)\r\n"
        "[workspace]\r\n"
        "members = [\r\n"
        "    \"lib/core\",\r\n"
        "    \"lib/std\",\r\n"
        "    \"lib/test\",\r\n"
        "    \"lib/coverage\",\r\n"
        "]\r\n";

    auto m = parse_text(text);
    ASSERT_TRUE(m.has_value());
    EXPECT_EQ(m->package.name, "tml");
    EXPECT_EQ(m->package.version, "0.1.0");
    EXPECT_EQ(m->package.edition, "2025");
    ASSERT_EQ(m->workspace.members.size(), 4u);
    EXPECT_EQ(m->workspace.members[0], "lib/core");
    EXPECT_EQ(m->workspace.members[1], "lib/std");
    EXPECT_EQ(m->workspace.members[2], "lib/test");
    EXPECT_EQ(m->workspace.members[3], "lib/coverage");
}

// ============================================================================
// Control: a single comment line already worked before the fix
// ============================================================================

TEST(ManifestParserTest, SingleCommentLineBetweenKeys) {
    auto m = parse_text("[package]\n"
                        "name = \"alpha\"\n"
                        "# one comment\n"
                        "version = \"1.2.3\"\n");
    ASSERT_TRUE(m.has_value());
    EXPECT_EQ(m->package.name, "alpha");
    EXPECT_EQ(m->package.version, "1.2.3");
}

// ============================================================================
// Two or more consecutive comment lines (failed before the fix)
// ============================================================================

TEST(ManifestParserTest, TwoCommentLinesBetweenKeys) {
    auto m = parse_text("[package]\n"
                        "name = \"alpha\"\n"
                        "# first\n"
                        "# second\n"
                        "version = \"1.2.3\"\n");
    ASSERT_TRUE(m.has_value());
    EXPECT_EQ(m->package.name, "alpha");
    EXPECT_EQ(m->package.version, "1.2.3");
}

TEST(ManifestParserTest, CommentBlockRightAfterSectionHeader) {
    auto m = parse_text("[package]\n"
                        "# one\n"
                        "# two\n"
                        "# three\n"
                        "# four\n"
                        "name = \"alpha\"\n"
                        "version = \"1.2.3\"\n");
    ASSERT_TRUE(m.has_value());
    EXPECT_EQ(m->package.name, "alpha");
    EXPECT_EQ(m->package.version, "1.2.3");
}

TEST(ManifestParserTest, TwoCommentLinesRightAfterSectionHeader) {
    auto m = parse_text("[package]\n"
                        "# one\n"
                        "# two\n"
                        "name = \"alpha\"\n"
                        "version = \"1.2.3\"\n");
    ASSERT_TRUE(m.has_value());
    EXPECT_EQ(m->package.name, "alpha");
    EXPECT_EQ(m->package.version, "1.2.3");
}

TEST(ManifestParserTest, ThreeCommentLinesRightAfterSectionHeader) {
    auto m = parse_text("[package]\n"
                        "# one\n"
                        "# two\n"
                        "# three\n"
                        "name = \"alpha\"\n"
                        "version = \"1.2.3\"\n");
    ASSERT_TRUE(m.has_value());
    EXPECT_EQ(m->package.name, "alpha");
    EXPECT_EQ(m->package.version, "1.2.3");
}

TEST(ManifestParserTest, CommentBlockBetweenKeys) {
    auto m = parse_text("[package]\n"
                        "name = \"alpha\"\n"
                        "# one\n"
                        "# two\n"
                        "# three\n"
                        "# four\n"
                        "# five\n"
                        "version = \"1.2.3\"\n");
    ASSERT_TRUE(m.has_value());
    EXPECT_EQ(m->package.name, "alpha");
    EXPECT_EQ(m->package.version, "1.2.3");
}

TEST(ManifestParserTest, CommentBlockBetweenKeysCrlf) {
    auto m = parse_text(to_crlf("[package]\n"
                                "name = \"alpha\"\n"
                                "# one\n"
                                "# two\n"
                                "# three\n"
                                "version = \"1.2.3\"\n"));
    ASSERT_TRUE(m.has_value());
    EXPECT_EQ(m->package.name, "alpha");
    EXPECT_EQ(m->package.version, "1.2.3");
}

TEST(ManifestParserTest, CommentLinesSeparatedByBlankLines) {
    auto m = parse_text("[package]\n"
                        "name = \"alpha\"\n"
                        "\n"
                        "# one\n"
                        "\n"
                        "# two\n"
                        "\n"
                        "\n"
                        "# three\n"
                        "\n"
                        "version = \"1.2.3\"\n");
    ASSERT_TRUE(m.has_value());
    EXPECT_EQ(m->package.name, "alpha");
    EXPECT_EQ(m->package.version, "1.2.3");
}

TEST(ManifestParserTest, CommentBlockBeforeWorkspaceSection) {
    auto m = parse_text("[package]\n"
                        "name = \"alpha\"\n"
                        "version = \"1.2.3\"\n"
                        "\n"
                        "# one\n"
                        "# two\n"
                        "# three\n"
                        "# four\n"
                        "[workspace]\n"
                        "members = [\"lib/a\", \"lib/b\"]\n");
    ASSERT_TRUE(m.has_value());
    EXPECT_EQ(m->package.name, "alpha");
    EXPECT_EQ(m->package.version, "1.2.3");
    ASSERT_EQ(m->workspace.members.size(), 2u);
    EXPECT_EQ(m->workspace.members[0], "lib/a");
    EXPECT_EQ(m->workspace.members[1], "lib/b");
}

TEST(ManifestParserTest, CommentBlockBeforeDependenciesSection) {
    auto m = parse_text("[package]\n"
                        "name = \"alpha\"\n"
                        "version = \"1.2.3\"\n"
                        "# one\n"
                        "# two\n"
                        "# three\n"
                        "[dependencies]\n"
                        "core = { path = \"../core\" }\n");
    ASSERT_TRUE(m.has_value());
    EXPECT_EQ(m->package.name, "alpha");
    EXPECT_EQ(m->package.version, "1.2.3");
    ASSERT_EQ(m->dependencies.size(), 1u);
    ASSERT_EQ(m->dependencies.count("core"), 1u);
    EXPECT_EQ(m->dependencies.at("core").path, "../core");
}

TEST(ManifestParserTest, CommentBlockAtStartOfWorkspace) {
    auto m = parse_text("[workspace]\n"
                        "# one\n"
                        "# two\n"
                        "# three\n"
                        "# four\n"
                        "members = [\"lib/a\"]\n");
    ASSERT_TRUE(m.has_value());
    ASSERT_EQ(m->workspace.members.size(), 1u);
    EXPECT_EQ(m->workspace.members[0], "lib/a");
}

TEST(ManifestParserTest, CommentBlockAtStartOfDependencies) {
    auto m = parse_text("[dependencies]\n"
                        "# one\n"
                        "# two\n"
                        "# three\n"
                        "core = { path = \"../core\" }\n"
                        "# four\n"
                        "# five\n"
                        "# six\n"
                        "std = { path = \"../std\" }\n");
    ASSERT_TRUE(m.has_value());
    ASSERT_EQ(m->dependencies.size(), 2u);
    EXPECT_EQ(m->dependencies.at("core").path, "../core");
    EXPECT_EQ(m->dependencies.at("std").path, "../std");
}

TEST(ManifestParserTest, IndentedCommentLines) {
    auto m = parse_text("[package]\n"
                        "name = \"alpha\"\n"
                        "  # spaces\n"
                        "\t# tab\n"
                        "    \t# mixed\n"
                        "  # more spaces\n"
                        "version = \"1.2.3\"\n");
    ASSERT_TRUE(m.has_value());
    EXPECT_EQ(m->package.name, "alpha");
    EXPECT_EQ(m->package.version, "1.2.3");
}

TEST(ManifestParserTest, TrailingCommentThenCommentBlock) {
    auto m = parse_text("[package]\n"
                        "name = \"alpha\" # trailing\n"
                        "# one\n"
                        "# two\n"
                        "# three\n"
                        "version = \"1.2.3\"\n");
    ASSERT_TRUE(m.has_value());
    EXPECT_EQ(m->package.name, "alpha");
    EXPECT_EQ(m->package.version, "1.2.3");
}

TEST(ManifestParserTest, CommentBlockAtEndOfFileWithoutNewline) {
    auto m = parse_text("[package]\n"
                        "name = \"alpha\"\n"
                        "version = \"1.2.3\"\n"
                        "# one\n"
                        "# two\n"
                        "# three\n"
                        "# four");
    ASSERT_TRUE(m.has_value());
    EXPECT_EQ(m->package.name, "alpha");
    EXPECT_EQ(m->package.version, "1.2.3");
}

// ============================================================================
// Quoted '#', comments on header lines, trailing comments after each value kind
// ============================================================================

TEST(ManifestParserTest, QuotedHashInStringIsNotAComment) {
    auto m = parse_text("[dependencies]\n"
                        "foo = \"1.0 # not a comment\"\n"
                        "# bar = \"9.9\"\n"
                        "# baz = \"9.9\"\n"
                        "# qux = { path = \"../qux\" }\n"
                        "std = \"2.0\"\n");
    ASSERT_TRUE(m.has_value());
    ASSERT_EQ(m->dependencies.size(), 2u);
    EXPECT_EQ(m->dependencies.at("foo").version, "1.0 # not a comment");
    EXPECT_EQ(m->dependencies.at("std").version, "2.0");
    EXPECT_EQ(m->dependencies.count("bar"), 0u);
    EXPECT_EQ(m->dependencies.count("baz"), 0u);
    EXPECT_EQ(m->dependencies.count("qux"), 0u);
}

TEST(ManifestParserTest, CommentOnSectionHeaderLine) {
    auto m = parse_text("[package] # the package\n"
                        "name = \"alpha\"\n"
                        "[workspace] # the members\n"
                        "# one\n"
                        "# two\n"
                        "members = [\"lib/a\"]\n");
    ASSERT_TRUE(m.has_value());
    EXPECT_EQ(m->package.name, "alpha");
    ASSERT_EQ(m->workspace.members.size(), 1u);
    EXPECT_EQ(m->workspace.members[0], "lib/a");
}

TEST(ManifestParserTest, TrailingCommentsAfterNonStringValues) {
    auto m = parse_text("[workspace]\n"
                        "members = [\"lib/a\"] # array\n"
                        "# one\n"
                        "# two\n"
                        "\n"
                        "[dependencies]\n"
                        "core = { path = \"../core\" } # inline table\n"
                        "# three\n"
                        "# four\n"
                        "std = \"1.0\"\n"
                        "\n"
                        "[build]\n"
                        "optimization-level = 2 # number\n"
                        "# five\n"
                        "# six\n"
                        "verbose = true # boolean\n"
                        "# seven\n"
                        "# eight\n"
                        "emit-ir = true\n");
    ASSERT_TRUE(m.has_value());
    ASSERT_EQ(m->workspace.members.size(), 1u);
    EXPECT_EQ(m->workspace.members[0], "lib/a");
    ASSERT_EQ(m->dependencies.size(), 2u);
    EXPECT_EQ(m->dependencies.at("core").path, "../core");
    EXPECT_EQ(m->dependencies.at("std").version, "1.0");
    EXPECT_EQ(m->build.optimization_level, 2);
    EXPECT_TRUE(m->build.verbose);
    EXPECT_TRUE(m->build.emit_ir);
}

// ============================================================================
// Comment runs in [lib], [[bin]] and [build]
// ============================================================================

TEST(ManifestParserTest, CommentRunsInLibAndBinSections) {
    auto m = parse_text("[lib]\n"
                        "# one\n"
                        "# two\n"
                        "# three\n"
                        "path = \"src/mylib.tml\"\n"
                        "# four\n"
                        "# five\n"
                        "name = \"mylib\"\n"
                        "\n"
                        "# six\n"
                        "# seven\n"
                        "# eight\n"
                        "[[bin]]\n"
                        "# nine\n"
                        "# ten\n"
                        "# eleven\n"
                        "name = \"tool\"\n"
                        "# twelve\n"
                        "# thirteen\n"
                        "path = \"src/tool.tml\"\n");
    ASSERT_TRUE(m.has_value());
    ASSERT_TRUE(m->lib.has_value());
    EXPECT_EQ(m->lib->path, "src/mylib.tml");
    EXPECT_EQ(m->lib->name, "mylib");
    ASSERT_EQ(m->bins.size(), 1u);
    EXPECT_EQ(m->bins[0].name, "tool");
    EXPECT_EQ(m->bins[0].path, "src/tool.tml");
}

TEST(ManifestParserTest, CommentRunsInBuildSection) {
    auto m = parse_text("[build]\n"
                        "# one\n"
                        "# two\n"
                        "# three\n"
                        "opt-level = 3\n"
                        "# four\n"
                        "# five\n"
                        "# six\n"
                        "parallel = false\n");
    ASSERT_TRUE(m.has_value());
    EXPECT_EQ(m->build.optimization_level, 3);
    EXPECT_FALSE(m->build.parallel);
}

// ============================================================================
// Files with only comments, and malformed input after a comment run
// ============================================================================

TEST(ManifestParserTest, FileWithOnlyComments) {
    auto m = parse_text("# one\n"
                        "# two\n"
                        "\n"
                        "# three\n"
                        "# name = \"ghost\"\n"
                        "# four");
    ASSERT_TRUE(m.has_value());
    EXPECT_TRUE(m->package.name.empty());
    EXPECT_TRUE(m->workspace.members.empty());
    EXPECT_TRUE(m->dependencies.empty());
    EXPECT_TRUE(m->bins.empty());
}

TEST(ManifestParserTest, MissingEqualsAfterCommentRunIsRejected) {
    auto m = parse_text("[package]\n"
                        "name = \"alpha\"\n"
                        "# one\n"
                        "# two\n"
                        "# three\n"
                        "version \"1.2.3\"\n");
    EXPECT_FALSE(m.has_value());
}

TEST(ManifestParserTest, UnterminatedStringAfterCommentRunIsRejected) {
    auto m = parse_text("[package]\n"
                        "# one\n"
                        "# two\n"
                        "# three\n"
                        "name = \"alpha\n");
    EXPECT_FALSE(m.has_value());
}

// ============================================================================
// Comments inside arrays (already worked before the fix; guard for the earlier array fix)
// ============================================================================

TEST(ManifestParserTest, CommentBlockInsideMembersArray) {
    auto m = parse_text("[workspace]\n"
                        "members = [\n"
                        "    \"lib/a\",\n"
                        "    # one\n"
                        "    # two\n"
                        "    # three\n"
                        "    \"lib/b\",\n"
                        "    # four\n"
                        "    # five\n"
                        "    # six\n"
                        "]\n"
                        "\n"
                        "[package]\n"
                        "name = \"alpha\"\n");
    ASSERT_TRUE(m.has_value());
    ASSERT_EQ(m->workspace.members.size(), 2u);
    EXPECT_EQ(m->workspace.members[0], "lib/a");
    EXPECT_EQ(m->workspace.members[1], "lib/b");
    EXPECT_EQ(m->package.name, "alpha");
}
