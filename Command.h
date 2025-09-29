#pragma once
#include <string>
#include <vector>
#include <regex>

struct Command {
    char cmd;
    int arg1;
    int arg2;
};

Command getCommand(const std::string&);