#pragma once
#include <windows.h>
#include <functional>
#include <atomic>
#include <unordered_set>

class KeyboardLLHook {
public:
    using Callback = std::function<bool(DWORD vkCode)>;

    explicit KeyboardLLHook(Callback onKey);

    ~KeyboardLLHook();

    KeyboardLLHook(const KeyboardLLHook &) = delete;

    KeyboardLLHook &operator=(const KeyboardLLHook &) = delete;

    bool IsValid() const { return hook_ != nullptr; }

private:
    HHOOK hook_ = nullptr;
    Callback callback_;
    std::unordered_set<DWORD> pressedKeys_;
    static std::atomic<KeyboardLLHook*> instance_;

    static LRESULT CALLBACK HookProc(int code, WPARAM wParam, LPARAM lParam);
};
