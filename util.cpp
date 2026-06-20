#include "util.h"
#include <windows.h>
#include <string>

std::string GetLastErrorAsString() {
    const DWORD errorCode = GetLastError();
    LPSTR msgBuf = nullptr;
    const DWORD len = FormatMessageA(
        FORMAT_MESSAGE_ALLOCATE_BUFFER |
        FORMAT_MESSAGE_FROM_SYSTEM |
        FORMAT_MESSAGE_IGNORE_INSERTS,
        nullptr,
        errorCode,
        0,
        reinterpret_cast<LPSTR>(&msgBuf),
        0,
        nullptr
    );
    std::string result;
    if (len > 0 && msgBuf) {
        result.assign(msgBuf, len);
        while (!result.empty() && (result.back() == '\n' || result.back() == '\r')) {
            result.pop_back();
        }
    }
    if (msgBuf) {
        LocalFree(msgBuf);
    }
    if (result.empty()) {
        result = "Error " + std::to_string(errorCode);
    }
    return result;
}
