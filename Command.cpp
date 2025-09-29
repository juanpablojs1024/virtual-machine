#include "Command.h"

// given the command of the user, return the structure of the command as cmd, arg1 and arg2
Command getCommand(const std::string& option) {
    // regular expression to extract command arguments
    std::regex pattern(R"(^(\S+)(?:\s+(\d+))?(?:\s+(\d+))?$)");
    // list of possible commands
    std::vector<std::string> commands = {"execute", "go", "registers", "code", "data", "trace", "init", "help", "finish"};
    std::smatch matches;
    // initialize default command values
    Command command{};
    command.cmd = '\0';
    command.arg1 = -1;
    command.arg2 = 1;

    // given the regex, divide the command into arguments.
    if (std::regex_match(option, matches, pattern)) {
        std::string cmd = matches[1].str();
        std::transform(cmd.begin(), cmd.end(), cmd.begin(),
                       [](unsigned char c){ return std::tolower(c); });

        // if the command is unknown and not a single char, return default
        if (std::find(commands.begin(), commands.end(), cmd) == commands.end() && cmd.size() != 1) {
            return command;
        }

        // reduce the command to first char
        command.cmd = cmd[0];

        // fill args1 and arg2 if existing
        if (matches[2].matched) command.arg1 = std::stoi(matches[2].str());
        if (matches[3].matched) command.arg2 = std::stoi(matches[3].str());
    }

    return command;
}