#include "cppstarter/greeter.hpp"

#include <gtest/gtest.h>

TEST(Greeter, GreetsByName) {
    EXPECT_EQ(cppstarter::greeting("Ada"), "Hello, Ada!");
}
