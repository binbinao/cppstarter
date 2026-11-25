#include "cppstarter/greeter.hpp"

#include <gtest/gtest.h>

TEST(Greeter, GreetsByName) {
    EXPECT_EQ(cppstarter::greeting("Ada"), "Hello, Ada!");
}

TEST(Greeter, HandlesEmptyName) {
    EXPECT_EQ(cppstarter::greeting(""), "Hello, !");
}

TEST(Greeter, HandlesUtf8Name) {
    EXPECT_EQ(cppstarter::greeting("世界"), "Hello, 世界!");
}

TEST(Greeter, HandlesLongName) {
    const std::string name(10'000, 'a');
    EXPECT_EQ(cppstarter::greeting(name).size(), name.size() + 8);
}
