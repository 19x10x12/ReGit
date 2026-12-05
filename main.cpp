#include <windows.h>
#include <string>
#include <cstdio>

#define ID_EDIT_URL     101
#define ID_BTN_CLONE    102
#define ID_BTN_STATUS   103
#define ID_BTN_PULL     104
#define ID_BTN_ADD      105
#define ID_EDIT_MSG     106
#define ID_BTN_COMMIT   107
#define ID_BTN_PUSH     108
#define ID_EDIT_OUTPUT  109

HWND hEditUrl, hEditMsg, hEditOutput;

// Voert een commando uit op de achtergrond en vangt de tekst op
std::string RunCommand(const std::string& cmd) {
    std::string fullCmd = cmd + " 2>&1";
    std::string result = "> " + cmd + "\r\n----------------------------------------\r\n";
    char buffer[256];

    FILE* pipe = _popen(fullCmd.c_str(), "r");
    if (!pipe) return "Fout bij uitvoeren van commando.\r\n";

    while (fgets(buffer, sizeof(buffer), pipe) != NULL) {
        std::string line(buffer);
        // Zet \n om naar \r\n voor Windows tekstvakken
        size_t pos = 0;
        while ((pos = line.find('\n', pos)) != std::string::npos) {
            if (pos == 0 || line[pos - 1] != '\r') {
                line.replace(pos, 1, "\r\n");
                pos += 2;
            } else {
                pos += 1;
            }
        }
        result += line;
    }
    _pclose(pipe);
    result += "\r\nKlaar!\r\n";
    return result;
}

void ExecuteAndShow(HWND hwnd, const std::string& cmd) {
    SetWindowTextA(hEditOutput, "Bezig met uitvoeren, even geduld...");
    UpdateWindow(hwnd);
    std::string output = RunCommand(cmd);
    SetWindowTextA(hEditOutput, output.c_str());
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_CREATE: {
            HFONT hFont = CreateFontA(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");

            auto SetFont = [&](HWND h) { SendMessage(h, WM_SETFONT, (WPARAM)hFont, TRUE); };

            // --- Sectie 1: Clone ---
            HWND lbl1 = CreateWindowA("STATIC", "GitHub Repository URL:", WS_VISIBLE | WS_CHILD, 20, 15, 200, 20, hwnd, NULL, NULL, NULL);
            SetFont(lbl1);

            hEditUrl = CreateWindowA("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL, 20, 40, 380, 26, hwnd, (HMENU)ID_EDIT_URL, NULL, NULL);
            SetFont(hEditUrl);

            HWND btnClone = CreateWindowA("BUTTON", "Clone Repo", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON, 410, 40, 120, 26, hwnd, (HMENU)ID_BTN_CLONE, NULL, NULL);
            SetFont(btnClone);

            // --- Sectie 2: Snelle acties ---
            HWND btnStatus = CreateWindowA("BUTTON", "Git Status", WS_VISIBLE | WS_CHILD, 20, 85, 160, 32, hwnd, (HMENU)ID_BTN_STATUS, NULL, NULL);
            HWND btnPull   = CreateWindowA("BUTTON", "Git Pull",   WS_VISIBLE | WS_CHILD, 195, 85, 160, 32, hwnd, (HMENU)ID_BTN_PULL, NULL, NULL);
            HWND btnAdd    = CreateWindowA("BUTTON", "Git Add .",  WS_VISIBLE | WS_CHILD, 370, 85, 160, 32, hwnd, (HMENU)ID_BTN_ADD, NULL, NULL);
            SetFont(btnStatus); SetFont(btnPull); SetFont(btnAdd);

            // --- Sectie 3: Commit & Push ---
            HWND lbl2 = CreateWindowA("STATIC", "Commit bericht:", WS_VISIBLE | WS_CHILD, 20, 135, 200, 20, hwnd, NULL, NULL, NULL);
            SetFont(lbl2);

            hEditMsg = CreateWindowA("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL, 20, 160, 280, 26, hwnd, (HMENU)ID_EDIT_MSG, NULL, NULL);
            SetFont(hEditMsg);

            HWND btnCommit = CreateWindowA("BUTTON", "Commit", WS_VISIBLE | WS_CHILD, 310, 160, 105, 26, hwnd, (HMENU)ID_BTN_COMMIT, NULL, NULL);
            HWND btnPush   = CreateWindowA("BUTTON", "Git Push", WS_VISIBLE | WS_CHILD, 425, 160, 105, 26, hwnd, (HMENU)ID_BTN_PUSH, NULL, NULL);
            SetFont(btnCommit); SetFont(btnPush);

            // --- Sectie 4: Output scherm ---
            HWND lbl3 = CreateWindowA("STATIC", "Output:", WS_VISIBLE | WS_CHILD, 20, 205, 200, 20, hwnd, NULL, NULL, NULL);
            SetFont(lbl3);

            hEditOutput = CreateWindowA("EDIT", "Welkom bij ReGit! Plak een link of klik op een knop.",
                WS_VISIBLE | WS_CHILD | WS_BORDER | WS_VSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_READONLY,
                20, 230, 510, 210, hwnd, (HMENU)ID_EDIT_OUTPUT, NULL, NULL);
            SetFont(hEditOutput);
            break;
        }

        case WM_COMMAND: {
            char buf[512];
            switch (LOWORD(wParam)) {
                case ID_BTN_CLONE:
                    GetWindowTextA(hEditUrl, buf, sizeof(buf));
                    if (strlen(buf) > 0)
                        ExecuteAndShow(hwnd, std::string("git clone \"") + buf + "\"");
                    else
                        MessageBoxA(hwnd, "Plak eerst een GitHub URL!", "Let op", MB_ICONWARNING);
                    break;

                case ID_BTN_STATUS:
                    ExecuteAndShow(hwnd, "git status");
                    break;

                case ID_BTN_PULL:
                    ExecuteAndShow(hwnd, "git pull");
                    break;

                case ID_BTN_ADD:
                    ExecuteAndShow(hwnd, "git add .");
                    break;

                case ID_BTN_COMMIT:
                    GetWindowTextA(hEditMsg, buf, sizeof(buf));
                    if (strlen(buf) > 0)
                        ExecuteAndShow(hwnd, std::string("git commit -m \"") + buf + "\"");
                    else
                        MessageBoxA(hwnd, "Typ eerst een commit-bericht!", "Let op", MB_ICONWARNING);
                    break;

                case ID_BTN_PUSH:
                    ExecuteAndShow(hwnd, "git push");
                    break;
            }
            break;
        }

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcA(hwnd, uMsg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    const char CLASS_NAME[] = "ReGitWindowClass";

    WNDCLASSA wc = {};
    wc.lpfnWndProc   = WindowProc;
    wc.hInstance     = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor       = LoadCursor(NULL, IDC_ARROW);

    RegisterClassA(&wc);

    HWND hwnd = CreateWindowExA(
        0, CLASS_NAME, "ReGit - Desktop Git Tool",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 565, 500,
        NULL, NULL, hInstance, NULL
    );

    ShowWindow(hwnd, nCmdShow);

    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}
