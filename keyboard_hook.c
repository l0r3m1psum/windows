/* A simple Windows hook that remaps capslock to escape, compile with:
 * cl keyboard_hook.c User32.lib
 * Adapted from
 * https://stackoverflow.com/questions/17419562/how-to-remap-keyboard-key-in-c-with-lowlevelkeyboardproc
 */
#include <Windows.h>

HHOOK hHook = 0;

LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    int res = 0;
    if (nCode == HC_ACTION) {
        KBDLLHOOKSTRUCT* pKeyBoard = (KBDLLHOOKSTRUCT*)lParam;

        if (pKeyBoard->vkCode == VK_CAPITAL) {
            INPUT input = { 0 };
            input.type = INPUT_KEYBOARD;
            input.ki.wVk = VK_ESCAPE;
            if (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN) {
                // input.ki.dwFlags = KEYEVENTF_KEYDOWN; // This does not exists
            }
            if (wParam == WM_KEYUP || wParam == WM_SYSKEYUP) {
                input.ki.dwFlags = KEYEVENTF_KEYUP;
            }
            SendInput(1, &input, sizeof input);
            res = 1; // Do not process other events.
        }
    }

    if (res == 0) {
        res = CallNextHookEx(hHook, nCode, wParam, lParam);
    }
    return res;
}
int WINAPI WinMain(HINSTANCE hThisInstance, HINSTANCE hPrevInstance, LPSTR lpszArgument, int nCmdShow) {

    hHook = SetWindowsHookEx(WH_KEYBOARD_LL, &LowLevelKeyboardProc, hThisInstance, NULL);
    if (hHook == NULL) {
        MessageBox(NULL, "Error!", "Caption", MB_OK);
        return 1;
    }

    MSG messages;

    while (GetMessage(&messages, NULL, 0, 0)) {
        TranslateMessage(&messages);
        DispatchMessage(&messages);
    }

    return messages.wParam;
}
