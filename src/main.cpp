#include "cppstarter/cli.hpp"

#include <cstddef>
#include <exception>
#include <iostream>
#include <string_view>
#include <vector>

#ifndef CPPSTARTER_VERSION
#define CPPSTARTER_VERSION "0.0.0"
#endif

int main(int argc, char* argv[]) {
    try {
        std::vector<std::string_view> args;
        if (argc > 1) {
            args.reserve(static_cast<std::size_t>(argc - 1));
            for (int i = 1; i < argc; ++i) {
                args.emplace_back(argv[i]);
            }
        }

        const cppstarter::RunResult result = cppstarter::run(args, CPPSTARTER_VERSION);
        std::cout << result.output;
        std::cerr << result.error;
        return result.exit_code;
    } catch (const std::exception& error) {
        std::cerr << "error: " << error.what() << '\n';
        return 1;
    } catch (...) {
        std::cerr << "error: unknown failure\n";
        return 1;
    }
}
