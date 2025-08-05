#include <Windows.h>
#include <iostream>
#include "CustomLoader/Loader.h"

#define CUSTOM_LOADER_SIGNAL 0x1337

BOOL APIENTRY DllMain(
    HMODULE hModule,
    DWORD  ul_reason_for_call,
    LPVOID lpReserved)
{
    switch (ul_reason_for_call)
    {
    case CUSTOM_LOADER_SIGNAL: // Специальный сигнал для ручной инициализации
    case DLL_PROCESS_ATTACH:
    {
        // Инициализация консоли для отладки
        AllocConsole();
        freopen_s((FILE**)stdout, "CONOUT$", "w", stdout);
        
        if (!CustomLoader::Initialize(hModule))
        {
            std::cerr << "[!] Initialization failed!" << std::endl;
            FreeConsole();
            return FALSE;
        }
        
        std::cout << "[+] Loader initialized successfully" << std::endl;
        return TRUE;
    }

    case DLL_THREAD_ATTACH:
        // Можно добавить TLS-инициализацию
        break;

    case DLL_THREAD_DETACH:
        // TLS-очистка
        break;

    case DLL_PROCESS_DETACH:
        if (lpReserved != nullptr)
        {
            // Принудительная выгрузка (процесс завершается)
            CustomLoader::EmergencyCleanup();
        }
        else
        {
            // Нормальная выгрузка
            CustomLoader::Cleanup();
        }
        FreeConsole();
        break;
    }
    return TRUE;
}