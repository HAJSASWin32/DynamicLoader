#include <iostream>
#include <Windows.h>

template<typename FuncPtr>
FuncPtr DynamicLoad(const wchar_t* moduleName, const char* functionName, HMODULE& hModuleOut)
{
    hModuleOut = LoadLibraryW(moduleName);
    if (!hModuleOut)
    {
        std::cout << "Failed to load module: " << GetLastError() << std::endl;
        return nullptr;
    }
    FuncPtr pFunction = reinterpret_cast<FuncPtr>(GetProcAddress(hModuleOut, functionName));
    if (!pFunction)
    {
        std::cout << "Failed to load module: " << GetLastError() << std::endl;
        FreeLibrary(hModuleOut);
        hModuleOut = nullptr;
        return nullptr;
    }
    return pFunction;
}

typedef int(WINAPI* MessageBox_t)(HWND, LPCTSTR, LPCTSTR, UINT);


int main()
{
    HMODULE hUser32 = nullptr;
    MessageBox_t pMessageBox = DynamicLoad<MessageBox_t>(L"user32.dll", "MessageBox", hUser32);
    if (!pMessageBox)
    {
        std::cout << "Failed to dynamically load GetProcessWindowStation: " << GetLastError() << std::endl;
        return 1;
    }
    int result = pMessageBox(NULL, L"This is Loaded with DynamicLoader", L"DynamicLoader", MB_OK);
    return 0;
}