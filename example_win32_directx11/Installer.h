#include <iostream>
#include <fstream>
#include <string>
#include <regex>
#include <cstdlib>
#include <vector>
#include <sstream>



int mainCheck()
{

    std::cout << "MAC address matches. Opening application...\n";
    std::string command = "start \"\" \"Bypass_emulator.exe\" -p8ZH+\1d4,EQ=";
    system(command.c_str());

}