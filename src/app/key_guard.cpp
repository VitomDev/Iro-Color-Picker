#include "app/key_guard.h"

#include <windows.h>

#include <algorithm>
#include <iterator>

namespace iro {

namespace {

// Released keys end the guard on their own; this is the limit for one that never is.
constexpr UINT kGuardMilliseconds = 3000;
constexpr DWORD kPickerKeys[] = {VK_RETURN, VK_SPACE, VK_ESCAPE, VK_LEFT, VK_RIGHT, VK_UP, VK_DOWN};

// The guard outlives the picker, and a hook has no context: hence the globals.
HHOOK hook = nullptr;
UINT_PTR timer = 0;
bool held[256] = {};

void StopGuard() {
    if (hook) UnhookWindowsHookEx(hook);
    if (timer) KillTimer(nullptr, timer);
    hook = nullptr;
    timer = 0;
    std::fill(std::begin(held), std::end(held), false);
}

LRESULT CALLBACK KeyboardProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION) {
        const auto& key = *reinterpret_cast<const KBDLLHOOKSTRUCT*>(lParam);
        if (key.vkCode < 256 && held[key.vkCode]) {
            if ((key.flags & LLKHF_UP) == 0) return 1;
            // The release goes through, or Windows would think the key is still down.
            held[key.vkCode] = false;
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

}  // namespace

void GuardHeldKeys() {
    StopGuard();
    bool any = false;
    for (const DWORD key : kPickerKeys) {
        held[key] = GetAsyncKeyState(static_cast<int>(key)) < 0;
        any = any || held[key];
    }
    if (!any) return;
    hook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardProc, GetModuleHandleW(nullptr), 0);
    timer = SetTimer(nullptr, 0, kGuardMilliseconds, [](HWND, UINT, UINT_PTR, DWORD) { StopGuard(); });
}

}  // namespace iro
