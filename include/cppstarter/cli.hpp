#ifndef CPPSTARTER_CLI_HPP
#define CPPSTARTER_CLI_HPP

#include <span>
#include <string>
#include <string_view>

namespace cppstarter {

struct RunResult {
    int exit_code{0};
    std::string output;
    std::string error;
};

RunResult run(std::span<const std::string_view> args, std::string_view version);

} // namespace cppstarter

#endif // CPPSTARTER_CLI_HPP
