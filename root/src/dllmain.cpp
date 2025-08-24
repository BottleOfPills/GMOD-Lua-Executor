#include "include/Logger.h"
#include "include/Executor.h"
#include <external/MinHook/include/MinHook.h>

#include <fstream>

void Main(HMODULE hModule)
{
    MH_Initialize();

    Logger& logger = Logger::GetInstance();
    logger.Setup();
    logger.Log("Hello from Main\n");

    Executor& executor = Executor::GetInstance();
    executor.Setup();

    while (!GetAsyncKeyState(VK_INSERT))
    {
        if (GetAsyncKeyState(VK_F1) & 1)
        {
			std::ifstream file("SCRIPT_PATH");
			std::string script((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

            executor.RunScript(script);
        }

        Sleep(100);
    }

    logger.Shutdown();
    executor.Shutdown();

    MH_Uninitialize();
    FreeLibraryAndExitThread(hModule, 0);
}

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  ul_reason_for_call,
                       LPVOID lpReserved
                     )
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        DisableThreadLibraryCalls(hModule);
        CloseHandle(CreateThread(0, 0, (LPTHREAD_START_ROUTINE)Main, hModule, 0, 0));
        break;
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}

