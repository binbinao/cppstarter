#include "cppstarter/greeter.hpp"

#include <string>

namespace cppstarter {
std::string greeting(std::string_view name) {
    return "Hello, " + std::string{name} + "!";
}
} // namespace cppstarter
