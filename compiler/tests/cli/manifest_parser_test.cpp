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
// Error reports: first error, line and column (phase0o)
// ============================================================================

namespace {

/// Parses `text` and returns the parser's error (nullopt when it parsed).
std::optional<tml::cli::ManifestError> parse_error(const std::string& text) {
    SimpleTomlParser parser(text);
    auto m = parser.parse();
    if (m.has_value())
        return std::nullopt;
    return parser.error();
}

} // namespace

TEST(ManifestParserTest, UnterminatedStringIsReportedAtItsOpeningQuote) {
    auto e = parse_error("[package]\n"
                         "name = \"alpha\n");
    ASSERT_TRUE(e.has_value());
    EXPECT_EQ(e->line, 2);
    EXPECT_EQ(e->column, 8);
    EXPECT_EQ(e->message, "Unterminated string");
}

TEST(ManifestParserTest, MissingEqualsIsReportedAtTheEndOfTheKey) {
    auto e = parse_error("[package]\n"
                         "version \"1.2.3\"\n");
    ASSERT_TRUE(e.has_value());
    EXPECT_EQ(e->line, 2);
    EXPECT_EQ(e->column, 8);
    EXPECT_NE(e->message.find("Expected '='"), std::string::npos);
}

TEST(ManifestParserTest, OnlyTheFirstErrorIsKept) {
    // `name = 5` fails first; the cascade after it must not replace the report.
    auto e = parse_error("[package]\n"
                         "name = 5\n"
                         "version = \"1\"\n");
    ASSERT_TRUE(e.has_value());
    EXPECT_EQ(e->line, 2);
    EXPECT_EQ(e->column, 8);
    EXPECT_EQ(e->message, "Expected string");
}

TEST(ManifestParserTest, LineNumberCountsNewlinesInsideMultiLineValues) {
    auto e = parse_error("[workspace]\n"
                         "members = [\n"
                         "  \"a\",\n"
                         "  \"b\"\n"
                         "]\n"
                         "= \"x\"\n");
    ASSERT_TRUE(e.has_value());
    EXPECT_EQ(e->line, 6);
    EXPECT_EQ(e->column, 1);
}

TEST(ManifestParserTest, FromTextLabelsTheErrorWithThePath) {
    const fs::path path = fs::path("some") / "tml.toml";
    auto result = Manifest::from_text("[package]\nname = \"a\n", path);
    EXPECT_FALSE(result.manifest.has_value());
    ASSERT_TRUE(result.error.has_value());
    EXPECT_EQ(result.error->path, path);
    EXPECT_EQ(result.error->format(), "error: " + path.string() + ":2:8: Unterminated string");
}

TEST(ManifestParserTest, FromTextReadsAValidManifestWithoutError) {
    auto result = Manifest::from_text("[package]\nname = \"alpha\"\n", "tml.toml");
    ASSERT_TRUE(result.manifest.has_value());
    EXPECT_FALSE(result.error.has_value());
    EXPECT_EQ(result.manifest->package.name, "alpha");

    auto empty = Manifest::from_text("", "tml.toml");
    EXPECT_TRUE(empty.manifest.has_value());
    EXPECT_FALSE(empty.error.has_value());
}

TEST(ManifestParserTest, ErrorWithoutPositionFormatsWithoutLineAndColumn) {
    tml::cli::ManifestError error{fs::path("a") / "tml.toml", 0, 0, "cannot open file"};
    EXPECT_EQ(error.format(), "error: " + (fs::path("a") / "tml.toml").string() +
                                  ": cannot open file");
}

// ============================================================================
// Empty keys (G-087)
// ============================================================================

TEST(ManifestParserTest, EmptyKeyInPackageIsRejected) {
    auto e = parse_error("[package]\n"
                         "name = \"a\"\n"
                         "= \"x\"\n");
    ASSERT_TRUE(e.has_value());
    EXPECT_EQ(e->line, 3);
    EXPECT_EQ(e->column, 1);
    EXPECT_EQ(e->message, "Empty key before '='");
}

TEST(ManifestParserTest, EmptyKeyInDependenciesIsRejected) {
    auto e = parse_error("[dependencies]\n"
                         "= \"9.9\"\n");
    ASSERT_TRUE(e.has_value());
    EXPECT_EQ(e->line, 2);
    EXPECT_EQ(e->column, 1);
}

TEST(ManifestParserTest, EmptyKeyInEveryOtherSectionIsRejected) {
    for (const char* section : {"[workspace]", "[lib]", "[[bin]]", "[build]", "[profile.release]",
                                "[native-deps]", "[native-deps.libpq.win-x64]"}) {
        SCOPED_TRACE(section);
        auto e = parse_error(std::string(section) + "\n= \"x\"\n");
        ASSERT_TRUE(e.has_value());
        EXPECT_EQ(e->line, 2);
        EXPECT_EQ(e->message, "Empty key before '='");
    }
}

TEST(ManifestParserTest, EmptyKeyInsideAnInlineTableIsRejected) {
    auto e = parse_error("[dependencies]\n"
                         "foo = { = \"x\" }\n");
    ASSERT_TRUE(e.has_value());
    EXPECT_EQ(e->line, 2);
    EXPECT_EQ(e->column, 9);

    auto n = parse_error("[native-deps]\n"
                         "libpq = { = \"x\" }\n");
    ASSERT_TRUE(n.has_value());
    EXPECT_EQ(n->line, 2);
}

TEST(ManifestParserTest, ANonEmptyKeyStillParses) {
    auto m = parse_text("[package]\nname = \"a\"\n[dependencies]\nfoo = \"1\"\n");
    ASSERT_TRUE(m.has_value());
    EXPECT_EQ(m->dependencies.count("foo"), 1u);
    EXPECT_EQ(m->dependencies.count(""), 0u);
}

// ============================================================================
// Unknown keys in [lib] and [[bin]]
// ============================================================================

TEST(ManifestParserTest, UnknownKeysInLibAndBinAreConsumed) {
    auto m = parse_text("[lib]\n"
                        "crate-type = [\"rlib\"]\n"
                        "doc = false\n"
                        "extra = 5 # trailing\n"
                        "label = \"x\"\n"
                        "name = \"mylib\"\n"
                        "\n"
                        "[[bin]]\n"
                        "opt = { a = 1 }\n"
                        "name = \"app\"\n"
                        "path = \"main.tml\"\n");
    ASSERT_TRUE(m.has_value());
    ASSERT_TRUE(m->lib.has_value());
    EXPECT_EQ(m->lib->name, "mylib");
    ASSERT_EQ(m->bins.size(), 1u);
    EXPECT_EQ(m->bins[0].name, "app");
    EXPECT_EQ(m->bins[0].path, "main.tml");
}

TEST(ManifestParserTest, KnownLibKeysKeepTheirValues) {
    auto m = parse_text("[lib]\npath = \"src/x.tml\"\nlib-type = [\"dylib\"]\nemit-header = true\n");
    ASSERT_TRUE(m.has_value());
    EXPECT_EQ(m->lib->path, "src/x.tml");
    ASSERT_EQ(m->lib->lib_types.size(), 1u);
    EXPECT_EQ(m->lib->lib_types[0], "dylib");
    EXPECT_TRUE(m->lib->emit_header);
}

// ============================================================================
// Numbers (parse_number must never throw)
// ============================================================================

TEST(ManifestParserTest, MalformedNumbersAreParseErrorsNotExceptions) {
    for (const char* value : {"", "\"3\"", "-1", "true", "99999999999"}) {
        SCOPED_TRACE(value);
        std::optional<tml::cli::ManifestError> e;
        EXPECT_NO_THROW(e = parse_error(std::string("[build]\nopt-level = ") + value + "\n"));
        EXPECT_TRUE(e.has_value());
    }
}

TEST(ManifestParserTest, NumberOutOfRangeSaysSo) {
    auto e = parse_error("[build]\nopt-level = 99999999999\n");
    ASSERT_TRUE(e.has_value());
    EXPECT_EQ(e->line, 2);
    EXPECT_EQ(e->column, 13);
    EXPECT_NE(e->message.find("out of range"), std::string::npos);
}

TEST(ManifestParserTest, ValidNumbersStillParseInBuildAndProfile) {
    auto m = parse_text("[build]\noptimization-level = 3\n[profile.debug]\nopt-level = 0\n");
    ASSERT_TRUE(m.has_value());
    EXPECT_EQ(m->build.optimization_level, 3);
    ASSERT_EQ(m->profiles.count("debug"), 1u);
    EXPECT_EQ(m->profiles.at("debug").settings.optimization_level, 0);
}

// ============================================================================
// Comments and newlines inside inline tables
// ============================================================================

TEST(ManifestParserTest, CommentsAndNewlinesInsideADependencyInlineTable) {
    auto m = parse_text("[dependencies]\n"
                        "foo = {\n"
                        "  path = \"../foo\", # where\n"
                        "  # between\n"
                        "  version = \"1\" # last\n"
                        "}\n"
                        "bar = \"2\"\n");
    ASSERT_TRUE(m.has_value());
    ASSERT_EQ(m->dependencies.count("foo"), 1u);
    EXPECT_EQ(m->dependencies.at("foo").path, "../foo");
    EXPECT_EQ(m->dependencies.at("foo").version, "1");
    ASSERT_EQ(m->dependencies.count("bar"), 1u);
    EXPECT_EQ(m->dependencies.at("bar").version, "2");
}

TEST(ManifestParserTest, CommentRightAfterTheOpeningBraceAndBeforeTheClosingOne) {
    auto m = parse_text("[dependencies]\n"
                        "foo = { # open\n"
                        "  path = \"../foo\"\n"
                        "  # close next\n"
                        "}\n");
    ASSERT_TRUE(m.has_value());
    EXPECT_EQ(m->dependencies.at("foo").path, "../foo");
}

// ============================================================================
// [native-deps]
// ============================================================================

TEST(ManifestParserTest, NativeDepsInlineTableAndPlatformSections) {
    auto m = parse_text("[package]\n"
                        "name = \"postgresql\"\n"
                        "\n"
                        "[native-deps]\n"
                        "libpq = { lib = \"libpq\", version = \"16.0\", headers = [\"libpq-fe.h\"] }\n"
                        "\n"
                        "[native-deps.libpq.win-x64]\n"
                        "runtime = [\"libpq.dll\", \"libssl.dll\"]\n"
                        "link = [\"libpq.lib\"]\n"
                        "source = \"native/win-x64\"\n"
                        "download = \"https://example.invalid/pq.zip\"\n"
                        "sha256 = \"abc\"\n"
                        "\n"
                        "[native-deps.libpq.linux-x64]\n"
                        "runtime = [\"libpq.so.5\"]\n"
                        "source = \"native/linux-x64\"\n");
    ASSERT_TRUE(m.has_value());
    ASSERT_EQ(m->native_deps.count("libpq"), 1u);
    const auto& dep = m->native_deps.at("libpq");
    EXPECT_EQ(dep.name, "libpq");
    EXPECT_EQ(dep.lib, "libpq");
    EXPECT_EQ(dep.version, "16.0");
    ASSERT_EQ(dep.headers.size(), 1u);
    EXPECT_EQ(dep.headers[0], "libpq-fe.h");
    ASSERT_EQ(dep.platforms.size(), 2u);
    const auto& win = dep.platforms.at("win-x64");
    EXPECT_EQ(win.runtime.size(), 2u);
    ASSERT_EQ(win.link.size(), 1u);
    EXPECT_EQ(win.link[0], "libpq.lib");
    EXPECT_EQ(win.source, "native/win-x64");
    EXPECT_EQ(win.download, "https://example.invalid/pq.zip");
    EXPECT_EQ(win.sha256, "abc");
    EXPECT_EQ(dep.platforms.at("linux-x64").source, "native/linux-x64");
}

TEST(ManifestParserTest, NativeDepsInlineTableWithCommentsNewlinesAndUnknownKeys) {
    auto m = parse_text("[native-deps]\n"
                        "libpq = {\n"
                        "  lib = \"libpq\", # the library\n"
                        "  opt = true,\n"
                        "  note = \"x\",\n"
                        "  count = 3,\n"
                        "  # headers next\n"
                        "  headers = [\"a.h\"]\n"
                        "}\n");
    ASSERT_TRUE(m.has_value());
    const auto& dep = m->native_deps.at("libpq");
    EXPECT_EQ(dep.lib, "libpq");
    ASSERT_EQ(dep.headers.size(), 1u);
    EXPECT_EQ(dep.headers[0], "a.h");
}

TEST(ManifestParserTest, NativeDepsPlatformSectionConsumesUnknownKeys) {
    auto m = parse_text("[native-deps.libpq.win-x64]\n"
                        "debug = true\n"
                        "level = 3\n"
                        "tags = [\"a\"]\n"
                        "source = \"native/win-x64\"\n");
    ASSERT_TRUE(m.has_value());
    EXPECT_EQ(m->native_deps.at("libpq").platforms.at("win-x64").source, "native/win-x64");
}

TEST(ManifestParserTest, NativeDepsPlatformSectionBeforeItsTopLevelEntryCreatesTheEntry) {
    auto m = parse_text("[native-deps.libpq.win-x64]\n"
                        "link = [\"libpq.lib\"]\n");
    ASSERT_TRUE(m.has_value());
    ASSERT_EQ(m->native_deps.count("libpq"), 1u);
    EXPECT_EQ(m->native_deps.at("libpq").name, "libpq");
    EXPECT_TRUE(m->native_deps.at("libpq").lib.empty());
    EXPECT_EQ(m->native_deps.at("libpq").platforms.at("win-x64").link.size(), 1u);
}

TEST(ManifestParserTest, NativeDepsMissingEqualsIsRejected) {
    auto e = parse_error("[native-deps]\n"
                         "libpq { lib = \"libpq\" }\n");
    ASSERT_TRUE(e.has_value());
    EXPECT_EQ(e->line, 2);
    EXPECT_EQ(e->column, 6);
}

// ============================================================================
// Strings: a string ends at a raw newline; literal strings
// ============================================================================

TEST(ManifestParserTest, UnterminatedStringDoesNotPairWithALaterQuote) {
    auto e = parse_error("[package]\n"
                         "name = \"alpha\n"
                         "version = \"1\"\n");
    ASSERT_TRUE(e.has_value());
    EXPECT_EQ(e->line, 2);
    EXPECT_EQ(e->column, 8);
    EXPECT_EQ(e->message, "Unterminated string");
}

TEST(ManifestParserTest, LiteralStringsAreAcceptedAndKeepBackslashes) {
    auto m = parse_text("[package]\n"
                        "name = 'alpha'\n"
                        "version = 'a\\b'\n"
                        "[workspace]\n"
                        "members = ['x', \"y\"]\n"
                        "[dependencies]\n"
                        "foo = '1.0'\n");
    ASSERT_TRUE(m.has_value());
    EXPECT_EQ(m->package.name, "alpha");
    EXPECT_EQ(m->package.version, "a\\b");
    ASSERT_EQ(m->workspace.members.size(), 2u);
    EXPECT_EQ(m->workspace.members[0], "x");
    EXPECT_EQ(m->dependencies.at("foo").version, "1.0");
}

TEST(ManifestParserTest, LiteralStringWithANewlineIsUnterminated) {
    auto e = parse_error("[package]\n"
                         "name = 'alpha\n"
                         "version = '1'\n");
    ASSERT_TRUE(e.has_value());
    EXPECT_EQ(e->line, 2);
    EXPECT_EQ(e->column, 8);
    EXPECT_EQ(e->message, "Unterminated string");
}

TEST(ManifestParserTest, EscapedQuoteInABasicStringStillWorks) {
    auto m = parse_text("[package]\nname = \"a\\\"b\"\n");
    ASSERT_TRUE(m.has_value());
    EXPECT_EQ(m->package.name, "a\"b");
}

// ============================================================================
// Inline tables: unterminated, key without '=', unknown keys
// ============================================================================

TEST(ManifestParserTest, InlineTableThatNeverClosesIsReportedAtItsBrace) {
    auto e = parse_error("[dependencies]\n"
                         "foo = { path = \"x\"\n");
    ASSERT_TRUE(e.has_value());
    EXPECT_EQ(e->line, 2);
    EXPECT_EQ(e->column, 7);
    EXPECT_NE(e->message.find("Unterminated inline table"), std::string::npos);

    auto only_brace = parse_error("[dependencies]\nfoo = {\n");
    ASSERT_TRUE(only_brace.has_value());
    EXPECT_EQ(only_brace->line, 2);
    EXPECT_EQ(only_brace->column, 7);
}

TEST(ManifestParserTest, InlineTableThatClosesNeverBeforeASectionIsReportedAtItsBrace) {
    auto e = parse_error("[dependencies]\n"
                         "foo = { path = \"x\"\n"
                         "[build]\n"
                         "opt-level = 2\n");
    ASSERT_TRUE(e.has_value());
    EXPECT_EQ(e->line, 2);
    EXPECT_EQ(e->column, 7);
    EXPECT_NE(e->message.find("Unterminated inline table"), std::string::npos);
}

TEST(ManifestParserTest, NativeDepsInlineTableThatNeverClosesIsReportedAtItsBrace) {
    auto e = parse_error("[native-deps]\n"
                         "zlib = { lib = \"z\"\n");
    ASSERT_TRUE(e.has_value());
    EXPECT_EQ(e->line, 2);
    EXPECT_EQ(e->column, 8);
}

TEST(ManifestParserTest, InlineTableKeyWithoutEqualsIsReportedAtTheKey) {
    auto e = parse_error("[dependencies]\n"
                         "foo = { path }\n");
    ASSERT_TRUE(e.has_value());
    EXPECT_EQ(e->line, 2);
    EXPECT_EQ(e->column, 9);
    EXPECT_NE(e->message.find("Expected '='"), std::string::npos);
}

TEST(ManifestParserTest, InlineTableEntriesNeedASeparator) {
    auto e = parse_error("[dependencies]\n"
                         "foo = { path = \"x\" version = \"1\" }\n");
    EXPECT_TRUE(e.has_value());
}

TEST(ManifestParserTest, UnknownInlineTableKeysAreSkippedWhateverTheirValue) {
    auto m = parse_text("[dependencies]\n"
                        "foo = { version = \"1\", optional = true, features = [\"a\", \"b\"],\n"
                        "        extra = { y = 1 }, n = 3, s = 'x' }\n"
                        "bar = \"2\"\n");
    ASSERT_TRUE(m.has_value());
    EXPECT_EQ(m->dependencies.at("foo").version, "1");
    EXPECT_EQ(m->dependencies.at("bar").version, "2");

    auto n = parse_text("[native-deps]\n"
                        "zlib = { lib = \"z\", opt = false, tags = [1, 2], t = { a = 1 } }\n");
    ASSERT_TRUE(n.has_value());
    EXPECT_EQ(n->native_deps.at("zlib").lib, "z");
}

TEST(ManifestParserTest, KnownInlineTableKeyWithTheWrongKindOfValueIsRejected) {
    EXPECT_TRUE(parse_error("[dependencies]\nfoo = { path = 5 }\n").has_value());
    EXPECT_TRUE(parse_error("[dependencies]\nfoo = { version = true }\n").has_value());
    EXPECT_TRUE(parse_error("[native-deps]\nz = { lib = 5 }\n").has_value());
}

TEST(ManifestParserTest, DependencyValueMustBeAStringOrATable) {
    EXPECT_TRUE(parse_error("[dependencies]\nfoo = 5\n").has_value());
}

// ============================================================================
// Top level: BOM, junk lines, keys before the first section
// ============================================================================

TEST(ManifestParserTest, ALeadingByteOrderMarkIsIgnored) {
    auto m = parse_text("\xEF\xBB\xBF[package]\nname = \"alpha\"\n");
    ASSERT_TRUE(m.has_value());
    EXPECT_EQ(m->package.name, "alpha");

    auto e = parse_error("\xEF\xBB\xBF[package]\nname = \"alpha\n");
    ASSERT_TRUE(e.has_value());
    EXPECT_EQ(e->line, 2);
    EXPECT_EQ(e->column, 8);

    EXPECT_TRUE(parse_text("\xEF\xBB\xBF").has_value());
}

TEST(ManifestParserTest, JunkTopLevelLineIsAnError) {
    auto e = parse_error("package]\n"
                         "name = \"alpha\"\n");
    ASSERT_TRUE(e.has_value());
    EXPECT_EQ(e->line, 1);
    EXPECT_EQ(e->column, 8);
    EXPECT_NE(e->message.find("Expected '='"), std::string::npos);
}

TEST(ManifestParserTest, JunkLineInAnUnknownSectionIsAnError) {
    auto e = parse_error("[features]\n"
                         "default = [\"std\"]\n"
                         "junk line\n");
    ASSERT_TRUE(e.has_value());
    EXPECT_EQ(e->line, 3);
    EXPECT_EQ(e->column, 5);
}

TEST(ManifestParserTest, KeyValueBeforeTheFirstSectionIsConsumed) {
    auto m = parse_text("title = \"x\" # note\n"
                        "count = 3\n"
                        "[package]\n"
                        "name = \"alpha\"\n");
    ASSERT_TRUE(m.has_value());
    EXPECT_EQ(m->package.name, "alpha");
}

TEST(ManifestParserTest, DottedAndQuotedKeysInAnUnknownSectionAreConsumed) {
    auto m = parse_text("[features]\n"
                        "a.b = 1\n"
                        "\"q k\" = 'x'\n"
                        "default = []\n"
                        "[package]\n"
                        "name = \"alpha\"\n");
    ASSERT_TRUE(m.has_value());
    EXPECT_EQ(m->package.name, "alpha");
}

// ============================================================================
// Values that span lines in a key the reader does not know
// ============================================================================

TEST(ManifestParserTest, MultiLineUnknownValuesAreSkippedAsAWhole) {
    auto m = parse_text("[lib]\n"
                        "opt = {\n"
                        "  a = 1,\n"
                        "  b = [1, 2]\n"
                        "}\n"
                        "list = [\n"
                        "  \"x\", # ] a bracket in a comment\n"
                        "  \"y\"\n"
                        "]\n"
                        "name = \"mylib\"\n"
                        "\n"
                        "[package]\n"
                        "keywords = [\n"
                        "  \"a\",\n"
                        "  \"b\"\n"
                        "]\n"
                        "name = \"alpha\"\n");
    ASSERT_TRUE(m.has_value());
    EXPECT_EQ(m->lib->name, "mylib");
    EXPECT_EQ(m->package.name, "alpha");
}

TEST(ManifestParserTest, MultiLineUnknownValueThatNeverClosesIsReportedAtItsOpener) {
    auto e = parse_error("[lib]\n"
                         "opt = {\n"
                         "  a = 1\n");
    ASSERT_TRUE(e.has_value());
    EXPECT_EQ(e->line, 2);
    EXPECT_EQ(e->column, 7);
    EXPECT_NE(e->message.find("Unterminated inline table"), std::string::npos);

    auto a = parse_error("[lib]\nlist = [\n  \"x\",\n");
    ASSERT_TRUE(a.has_value());
    EXPECT_EQ(a->line, 2);
    EXPECT_EQ(a->column, 8);
    EXPECT_NE(a->message.find("Unterminated array"), std::string::npos);
}

// ============================================================================
// Booleans
// ============================================================================

TEST(ManifestParserTest, OnlyTrueAndFalseAreBooleans) {
    for (const char* value : {"1", "0", "True", "FALSE", "yes", "\"true\"", "tru"}) {
        SCOPED_TRACE(value);
        auto e = parse_error(std::string("[build]\ncache = ") + value + "\n");
        ASSERT_TRUE(e.has_value());
        EXPECT_EQ(e->line, 2);
        EXPECT_EQ(e->column, 9);
        EXPECT_EQ(e->message, "Expected true or false");
    }
    EXPECT_TRUE(parse_error("[build]\ncache =\n").has_value());
    EXPECT_TRUE(parse_error("[lib]\nemit-header = yes\n").has_value());
}

TEST(ManifestParserTest, TrueAndFalseStillParseAsBooleans) {
    auto m = parse_text("[build]\ncache = false\nparallel = true\nverbose = false\n"
                        "[lib]\nemit-header = true\n");
    ASSERT_TRUE(m.has_value());
    EXPECT_FALSE(m->build.cache);
    EXPECT_TRUE(m->build.parallel);
    EXPECT_FALSE(m->build.verbose);
    EXPECT_TRUE(m->lib->emit_header);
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
