#pragma once
#include <windows.h>

class TargetWindow {
public:
    TargetWindow() = default;

    void Launch(LPCSTR executable, LPCSTR windowClass, LPCSTR windowTitle);

    void ToggleFullscreen();

    HANDLE GetProcessHandle() const;

    void Kill();

    ~TargetWindow();

    TargetWindow(const TargetWindow &) = delete;

    TargetWindow &operator=(const TargetWindow &) = delete;

private:
    HWND hWnd_ = nullptr;
    HANDLE hProcess_ = nullptr;
    LONG_PTR windowStyle_ = 0;
    RECT windowRect_ = {};
    bool isFullscreen_ = false;
    bool toggling_ = false;

    void Create(LPCSTR executable);

    void Find(LPCSTR windowClass, LPCSTR windowTitle);

    void EnterFullscreen();

    void LeaveFullscreen();
};
