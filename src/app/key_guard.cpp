#include "app/key_guard.h"

#include <windows.h>

#include <algorithm>
#include <iterator>

namespace iro {

namespace {

// The limit, counted from the last repeat, for a release that never arrives.
constexpr UINT kGuardMilliseconds = 3000;
constexpr DWORD kPickerKeys[] = {VK_RETURN, VK_SPACE, VK_ESCAPE, VK_LEFT, VK_RIGHT, VK_UP, VK_DOWN};

// The guard outlives the picker, and a hook has no context: hence the globals.
HHOOK hook = nullptr;
UINT_PTR timer = 0;
ULONGLONG lastRepeat = 0;  // When a held key was last swallowed
bool held[256] = {};

void StopGuard() {
    if (hook) UnhookWindowsHookEx(hook);
    if (timer) KillTimer(nullptr, timer);
    hook = nullptr;
    timer = 0;
    std::fill(std::begin(held), std::end(held), false);
}

// Runs when the limit is over, or waits for the rest if keys kept repeating.
void CALLBACK StopGuardOnTime(HWND, UINT, UINT_PTR, DWORD) {
    const ULONGLONG quiet = GetTickCount64() - lastRepeat;
    if (quiet >= kGuardMilliseconds) {
        StopGuard();
    } else {
        timer = SetTimer(nullptr, timer, static_cast<UINT>(kGuardMilliseconds - quiet), StopGuardOnTime);
    }
}

LRESULT CALLBACK KeyboardProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION) {
        const auto& key = *reinterpret_cast<const KBDLLHOOKSTRUCT*>(lParam);
        if (key.vkCode < 256 && held[key.vkCode]) {
            if ((key.flags & LLKHF_UP) == 0) {
                lastRepeat = GetTickCount64();
                return 1;
            }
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
    lastRepeat = GetTickCount64();
    timer = SetTimer(nullptr, 0, kGuardMilliseconds, StopGuardOnTime);
}

}  // namespace iro
