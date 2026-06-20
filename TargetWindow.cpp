#include "TargetWindow.h"
#include <stdexcept>
#include "util.h"

void TargetWindow::Launch(const LPCSTR executable, const LPCSTR windowClass, const LPCSTR windowTitle) {
    Create(executable);
    Find(windowClass, windowTitle);
}

void TargetWindow::ToggleFullscreen() {
    if (toggling_ || !hWnd_ || !IsWindow(hWnd_)) {
        return;
    }
    toggling_ = true;
    struct ToggleGuard {
        bool &flag;
        ~ToggleGuard() { flag = false; }
    } guard{toggling_};
    isFullscreen_ ? LeaveFullscreen() : EnterFullscreen();
}

HANDLE TargetWindow::GetProcessHandle() const {
    return hProcess_;
}

void TargetWindow::Kill() {
    if (hProcess_) {
        ::TerminateProcess(hProcess_, 0);
        CloseHandle(hProcess_);
        hProcess_ = nullptr;
    }
}

TargetWindow::~TargetWindow() {
    if (hProcess_) {
        if (WaitForSingleObject(hProcess_, 0) == WAIT_TIMEOUT) {
            ::TerminateProcess(hProcess_, 0);
        }
        CloseHandle(hProcess_);
        hProcess_ = nullptr;
    }
}

void TargetWindow::Create(const LPCSTR executable) {
    STARTUPINFOA si = {sizeof(si)};
    PROCESS_INFORMATION pi;
    if (!CreateProcessA(executable, nullptr, nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) {
        throw std::runtime_error("CreateProcess failed: " + GetLastErrorAsString());
    }
    CloseHandle(pi.hThread);
    hProcess_ = pi.hProcess;
}

void TargetWindow::Find(const LPCSTR windowClass, const LPCSTR windowTitle) {
    for (int i = 1; i <= 10; i++) {
        hWnd_ = FindWindowA(windowClass, windowTitle);
        if (hWnd_ != nullptr) {
            return;
        }
        if (WaitForSingleObject(hProcess_, 0) == WAIT_OBJECT_0) {
            throw std::runtime_error("Process exited before window was found");
        }
        Sleep(1000);
    }
    throw std::runtime_error(std::string("FindWindow failed: ") + windowClass + " " + windowTitle);
}

void TargetWindow::EnterFullscreen() {
    windowStyle_ = GetWindowLongPtr(hWnd_, GWL_STYLE);
    GetWindowRect(hWnd_, &windowRect_);
    LONG_PTR style = windowStyle_;
    style &= ~(WS_CAPTION | WS_THICKFRAME | WS_SYSMENU | WS_MINIMIZEBOX | WS_MAXIMIZEBOX | WS_BORDER | WS_DLGFRAME);
    style |= WS_POPUP;
    SetWindowLongPtr(hWnd_, GWL_STYLE, style);
    const HMONITOR hMon = MonitorFromWindow(hWnd_, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi = {sizeof(mi)};
    GetMonitorInfo(hMon, &mi);
    const int x = mi.rcMonitor.left;
    const int y = mi.rcMonitor.top;
    const int w = mi.rcMonitor.right - mi.rcMonitor.left;
    const int h = mi.rcMonitor.bottom - mi.rcMonitor.top;
    SetWindowPos(hWnd_, nullptr, x, y, w, h,
                 SWP_FRAMECHANGED | SWP_SHOWWINDOW);
    isFullscreen_ = true;
}

void TargetWindow::LeaveFullscreen() {
    SetWindowLongPtr(hWnd_, GWL_STYLE, windowStyle_);
    SetWindowPos(
        hWnd_,
        nullptr,
        windowRect_.left,
        windowRect_.top,
        windowRect_.right - windowRect_.left,
        windowRect_.bottom - windowRect_.top,
        SWP_SHOWWINDOW | SWP_FRAMECHANGED
    );
    isFullscreen_ = false;
}
