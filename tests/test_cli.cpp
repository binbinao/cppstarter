#include "cppstarter/cli.hpp"

#include <gtest/gtest.h>
#include <initializer_list>
#include <string>
#include <string_view>
#include <vector>

namespace {
cppstarter::RunResult run_cli(std::initializer_list<std::string_view> args) {
    std::vector<std::string_view> values(args);
    return cppstarter::run(values, "0.1.0");
}
} // namespace

TEST(Cli, GreetsOneName) {
    const auto result = run_cli({"Ada"});

    EXPECT_EQ(result.exit_code, 0);
    EXPECT_EQ(result.output, "Hello, Ada!\n");
    EXPECT_TRUE(result.error.empty());
}

TEST(Cli, GreetsEmptyName) {
    const auto result = run_cli({""});

    EXPECT_EQ(result.exit_code, 0);
    EXPECT_EQ(result.output, "Hello, !\n");
}

TEST(Cli, RejectsMissingName) {
    const auto result = run_cli({});

    EXPECT_EQ(result.exit_code, 2);
    EXPECT_TRUE(result.output.empty());
    EXPECT_NE(result.error.find("expected exactly one name"), std::string::npos);
    EXPECT_NE(result.error.find("Try 'cppstarter --help'"), std::string::npos);
}

TEST(Cli, RejectsExtraArguments) {
    const auto result = run_cli({"Ada", "Bob"});

    EXPECT_EQ(result.exit_code, 2);
    EXPECT_TRUE(result.output.empty());
    EXPECT_NE(result.error.find("expected exactly one name"), std::string::npos);
}

TEST(Cli, PrintsHelp) {
    const auto result = run_cli({"--help"});

    EXPECT_EQ(result.exit_code, 0);
    EXPECT_NE(result.output.find("Usage: cppstarter <name>"), std::string::npos);
    EXPECT_TRUE(result.error.empty());
}

TEST(Cli, PrintsShortHelp) {
    const auto result = run_cli({"-h"});

    EXPECT_EQ(result.exit_code, 0);
    EXPECT_NE(result.output.find("Usage: cppstarter <name>"), std::string::npos);
}

TEST(Cli, PrintsVersion) {
    const auto result = run_cli({"--version"});

    EXPECT_EQ(result.exit_code, 0);
    EXPECT_EQ(result.output, "cppstarter 0.1.0\n");
    EXPECT_TRUE(result.error.empty());
}

TEST(Cli, RejectsUnknownOption) {
    const auto result = run_cli({"--verbose"});

    EXPECT_EQ(result.exit_code, 2);
    EXPECT_TRUE(result.output.empty());
    EXPECT_NE(result.error.find("unknown option: --verbose"), std::string::npos);
    EXPECT_NE(result.error.find("Try 'cppstarter --help'"), std::string::npos);
}
