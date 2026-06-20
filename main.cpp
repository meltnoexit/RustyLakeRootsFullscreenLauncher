#include <stdexcept>
#include <windows.h>
#include "TargetWindow.h"
#include "KeyboardLLHook.h"

int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR lpCmdLine, int nShowCmd) {
    UNREFERENCED_PARAMETER(hInstance);
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);
    UNREFERENCED_PARAMETER(nShowCmd);

    try {
        const auto kTargetExecutable = "RustyLakeRoots.exe";
        const auto kTargetWindowTitle = "Rusty Lake: Roots";
        const auto kTargetWindowClass = "ApolloRuntimeContentWindow";

        TargetWindow targetWindow;
        targetWindow.Launch(kTargetExecutable, kTargetWindowClass, kTargetWindowTitle);

        const KeyboardLLHook hook([&](const DWORD vkCode) -> bool {
            const HWND foreground = GetForegroundWindow();
            DWORD foregroundPid = 0;
            GetWindowThreadProcessId(foreground, &foregroundPid);
            if (foregroundPid != GetProcessId(targetWindow.GetProcessHandle())) {
                return false;
            }
            switch (vkCode) {
                case VK_F11:
                    targetWindow.ToggleFullscreen();
                    return true;
                case VK_ESCAPE:
                    targetWindow.Kill();
                    PostQuitMessage(0);
                    return true;
                default:
                    return false;
            }
        });
        if (!hook.IsValid()) {
            throw std::runtime_error("Failed to install keyboard hook");
        }

        MSG msg{};
        while (true) {
            const HANDLE hProc = targetWindow.GetProcessHandle();
            if (!hProc) {
                break;
            }
            const DWORD result = MsgWaitForMultipleObjects(1, &hProc, FALSE, INFINITE, QS_ALLINPUT);
            if (result == WAIT_OBJECT_0) {
                break;
            }
            if (result == WAIT_FAILED) {
                break;
            }
            if (result == WAIT_OBJECT_0 + 1) {
                while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
                    if (msg.message == WM_QUIT) {
                        return 0;
                    }
                    TranslateMessage(&msg);
                    DispatchMessage(&msg);
                }
            }
        }

        return 0;
    } catch (std::exception &e) {
        MessageBoxA(nullptr, e.what(), "Error", MB_ICONERROR);
        return 1;
    }
}
