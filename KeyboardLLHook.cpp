#include "KeyboardLLHook.h"
#include <stdexcept>

std::atomic<KeyboardLLHook *> KeyboardLLHook::instance_{nullptr};

KeyboardLLHook::KeyboardLLHook(Callback onKey)
    : callback_(std::move(onKey)) {
    if (KeyboardLLHook *expected = nullptr; !instance_.compare_exchange_strong(expected, this)) {
        throw std::runtime_error("Only one KeyboardLLHook instance allowed");
    }
    hook_ = SetWindowsHookEx(
        WH_KEYBOARD_LL,
        HookProc,
        GetModuleHandle(nullptr),
        0
    );
}

KeyboardLLHook::~KeyboardLLHook() {
    if (hook_) UnhookWindowsHookEx(hook_);
    instance_.store(nullptr);
}

LRESULT CALLBACK KeyboardLLHook::HookProc(int code, WPARAM wParam, LPARAM lParam) {
    if (auto *inst = instance_.load(); code == HC_ACTION && inst) {
        auto *pKey = reinterpret_cast<const KBDLLHOOKSTRUCT *>(lParam);

        if (wParam == WM_KEYUP || wParam == WM_SYSKEYUP) {
            inst->pressedKeys_.erase(pKey->vkCode);
        } else if (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN) {
            if (!inst->pressedKeys_.insert(pKey->vkCode).second) {
                return 1;
            }
            if (inst->callback_(pKey->vkCode)) {
                return 1;
            }
            inst->pressedKeys_.erase(pKey->vkCode);
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}
