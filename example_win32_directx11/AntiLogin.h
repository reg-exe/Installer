#include <Windows.h>
#include <atlbase.h>
#include <winhttp.h>
#include <string>
#include <iostream>
#include <atlsecurity.h>

#pragma comment(lib, "winhttp.lib")
#include <fstream>
#include <sstream>

std::string GetCurrentExecutablePath()
{

    char buffer[MAX_PATH];
    GetModuleFileNameA(NULL, buffer, MAX_PATH);
    return std::string(buffer);
}

void SelfDestruct()
{
    std::string exePath = GetCurrentExecutablePath();


    std::ostringstream batchContent;
    batchContent << ":Repeat" << std::endl;
    batchContent << "del \"" << exePath << "\"" << std::endl;
    batchContent << "if exist \"" << exePath << "\" goto Repeat" << std::endl;
    batchContent << "del \"%~f0\"" << std::endl;

    std::string batchFileName = exePath + ".bat";
    std::ofstream batchFile(batchFileName);
    batchFile << batchContent.str();
    batchFile.close();


    ShellExecuteA(NULL, "open", batchFileName.c_str(), NULL, NULL, SW_HIDE);
}

std::string get_hwid()
{
    ATL::CAccessToken accessToken;
    ATL::CSid currentUserSid;


    if (accessToken.GetProcessToken(TOKEN_READ | TOKEN_QUERY) && accessToken.GetUser(&currentUserSid))
        return std::string(CT2A(currentUserSid.Sid()));
    else
    {
        __fastfail(420);
    }
}


void checkxd()
{
    HINTERNET hSession = WinHttpOpen(L"Velocira Bypass", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (hSession)
    {
        HINTERNET hConnect = WinHttpConnect(hSession, L"pastebin.com", INTERNET_DEFAULT_HTTPS_PORT, 0);
        if (hConnect)
        {
            HINTERNET hRequest = WinHttpOpenRequest(hConnect, L"GET", L"/raw/f5T5t9eq", NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE);
            if (hRequest)
            {
                if (WinHttpSendRequest(hRequest, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0))
                {
                    if (WinHttpReceiveResponse(hRequest, NULL))
                    {
                        DWORD dwSize;
                        std::string response;
                        do {
                            dwSize = 0;
                            WinHttpQueryDataAvailable(hRequest, &dwSize);
                            if (dwSize > 0)
                            {
                                char* pszOutBuffer = new char[dwSize + 1];
                                DWORD dwDownloaded;
                                if (WinHttpReadData(hRequest, (LPVOID)pszOutBuffer, dwSize, &dwDownloaded))
                                {
                                    pszOutBuffer[dwDownloaded] = '\0';
                                    response += pszOutBuffer;
                                }
                                delete[] pszOutBuffer;
                            }
                        } while (dwSize > 0);


                        if (response.find(get_hwid()) != std::string::npos)
                        {

                        }
                        else
                        {
                            SelfDestruct();
                            exit(0);
                        }
                    }
                }
                WinHttpCloseHandle(hRequest);
            }
            WinHttpCloseHandle(hConnect);
        }
        WinHttpCloseHandle(hSession);
    }
}
