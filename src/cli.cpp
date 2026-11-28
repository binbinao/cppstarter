#include "cppstarter/cli.hpp"

#include "cppstarter/greeter.hpp"

#include <string>
#include <string_view>
#include <utility>

namespace cppstarter {
namespace {
constexpr std::string_view kProgram = "cppstarter";

std::string_view usage() {
    return "Usage: cppstarter <name>\n"
           "       cppstarter --help\n"
           "       cppstarter --version\n"
           "\n"
           "Print a greeting for <name>.\n";
}

RunResult failure(std::string message) {
    return {
        .exit_code = 2,
        .output = {},
        .error = "error: " + std::move(message) + "\nTry 'cppstarter --help' for usage.\n",
    };
}
} // namespace

RunResult run(std::span<const std::string_view> args, std::string_view version) {
    if (args.empty()) {
        return failure("expected exactly one name");
    }
    if (args.size() != 1) {
        return failure("expected exactly one name");
    }

    const std::string_view arg = args.front();
    if (arg == "--help" || arg == "-h") {
        return {.exit_code = 0, .output = std::string{usage()}, .error = {}};
    }
    if (arg == "--version") {
        return {
            .exit_code = 0,
            .output = std::string{kProgram} + " " + std::string{version} + "\n",
            .error = {},
        };
    }
    if (!arg.empty() && arg.front() == '-') {
        return failure("unknown option: " + std::string{arg});
    }

    return {.exit_code = 0, .output = greeting(arg) + "\n", .error = {}};
}
} // namespace cppstarter
