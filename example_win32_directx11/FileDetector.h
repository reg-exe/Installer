#include <windows.h>
#include <tlhelp32.h>
#include <string>
#include <unordered_set>
#include <thread>
#include <chrono>
#include <filesystem>
#include <iostream>






// Function to check if a process is running
bool CheckProcess(const char* processName, HANDLE hSnapshot)
{
    PROCESSENTRY32 pe;
    pe.dwSize = sizeof(PROCESSENTRY32);

    if (!Process32First(hSnapshot, &pe))
        return false;

    do {
        if (_stricmp(pe.szExeFile, processName) == 0)
            return true;
    } while (Process32Next(hSnapshot, &pe));

    return false;
}



bool fileExists2(const std::string& filename)
{
    return std::filesystem::exists(filename);
}

void FileDetector()
{
    std::string pathsToCheck[] = 
    {
        "C:\\Windows\\Capcom.sys",
        "C:\\Windows\\KsDumperDriver.sys",
        "C:\\Users\\" + std::string(getenv("username")) + "\\AppData\\Local\\dnSpy",
        "C:\\Users\\" + std::string(getenv("username")) + "\\AppData\\Roaming\\dnSpy",
        "C:\\Users\\" + std::string(getenv("username")) + "\\AppData\\Local\\Hex Rays",
        "C:\\Program Files\\Cheat Engine 7.5",
        "C:\\Program Files (x86)\\Cheat Engine 7.5",
        "C:\\Program Files\\IDA Freeware 8.3",
        "C:\\Program Files\\IDA Pro 8.3",
        "C:\\Program Files\\Cheat Engine 7.4",
        "C:\\Program Files (x86)\\Cheat Engine 7.4",
        "C:\\Program Files\\Cheat Engine",
        "C:\\Program Files (x86)\\Cheat Engine",
        "C:\\ProgramData\\Microsoft\\Windows\\Start Menu\\Programs\\Cheat Engine 7.5",
        "C:\\ProgramData\\Microsoft\\Windows\\Start Menu\\Programs\\Cheat Engine 7.4",
        "C:\\ProgramData\\Microsoft\\Windows\\Start Menu\\Programs\\Cheat Engine 7.3",
        "C:\\ProgramData\\Microsoft\\Windows\\Start Menu\\Programs\\Cheat Engine",
        "C:\\Users\\" + std::string(getenv("username")) + "\\AppData\\Local\\dnSpy",
        "C:\\Users\\" + std::string(getenv("username")) + "\\AppData\\Roaming\\dnSpy"
    };

    for (const auto& path : pathsToCheck)
    {
        if (fileExists2(path))
        {
            std::string message = "Detected file: " + path + ", Please uninstall it or contact Smartyxd & Snakey.";
            MessageBoxA(NULL, message.c_str(), "Warning", MB_OK | MB_ICONWARNING);
            exit(0);
        }
    }

    std::filesystem::remove("C:\\Program Files (x86)\\Cheat Engine"); // Example of file removal
}


