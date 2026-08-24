#include <iostream>
#include <string>
#include <termios.h>
#include <unistd.h>

#include "utils/InputUtils.h"

std::string getHiddenPassword() {

    std::string password;

    termios oldt;
    termios newt;

    tcgetattr(STDIN_FILENO, &oldt);

    newt = oldt;

    newt.c_lflag &= ~ECHO;

    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    std::getline(std::cin, password);

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

    std::cout << std::endl;

    return password;
}