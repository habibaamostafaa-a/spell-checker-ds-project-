
#define NOMINMAX

#include <windows.h>
#include <commdlg.h>
#include <richedit.h>

#include <string>
#include <vector>
#include <fstream>

#include "SpellChecker.h"

using namespace std;

#pragma comment(lib, "Comdlg32.lib")

// ==========================================
// GLOBAL VARIABLES
// ==========================================

SpellChecker spellChecker;

HWND inputBox = NULL;
HWND outputBox = NULL;

HFONT titleFont = NULL;
HFONT subtitleFont = NULL;
HFONT normalFont = NULL;
HFONT buttonFont = NULL;
HFONT labelFont = NULL;
HFONT resultsFont = NULL;

HBRUSH backgroundBrush = NULL;
HBRUSH whiteBrush = NULL;

COLORREF backgroundColor = RGB(20, 29, 48);
COLORREF textColor = RGB(245, 247, 255);
COLORREF accentColor = RGB(75, 130, 235);
COLORREF buttonColor = RGB(43, 61, 91);

enum {
    ID_LOAD = 1,
    ID_CHECK,
    ID_CORRECT,
    ID_AUTO,
    ID_SEARCH
};

// ==========================================
// HELPER FUNCTIONS
// ==========================================

string getInput() {

    int length = GetWindowTextLengthA(inputBox);

    string value(length + 1, '\0');

    GetWindowTextA(
        inputBox,
        &value[0],
        length + 1
    );

    value.resize(length);

    return value;
}

void showResult(const string& result) {

    SetWindowTextA(outputBox, result.c_str());

    SendMessageA(outputBox, EM_SETSEL, 0, 0);

    InvalidateRect(outputBox, NULL, TRUE);
    UpdateWindow(outputBox);
}

// ==========================================
// LOAD DICTIONARY
// ==========================================

void loadDictionary() {

    char filename[MAX_PATH] = {};

    OPENFILENAMEA ofn = {};

    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = GetParent(inputBox);
    ofn.lpstrFile = filename;
    ofn.nMaxFile = MAX_PATH;

    ofn.lpstrFilter =
        "Text Files (*.txt)\0*.txt\0All Files (*.*)\0*.*\0";

    ofn.Flags =
        OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;

    if (!GetOpenFileNameA(&ofn))
        return;

    ifstream file(filename);

    if (!file) {
        showResult("Could not open dictionary file.");
        return;
    }

    vector<string> loadedWords;
    string word;

    while (file >> word)
        loadedWords.push_back(word);

    file.close();

    if (loadedWords.empty()) {
        showResult("Dictionary is empty!");
        return;
    }

    spellChecker.setDictionary(loadedWords);

    showResult(
        "Dictionary loaded successfully!\r\n\r\n"
        "Total words: " +
        to_string(spellChecker.getWordCount())
    );
}

// ==========================================
// SPELL CHECKER FUNCTIONS
// ==========================================

void checkSpelling() {

    showResult(
        spellChecker.checkSpelling(getInput())
    );
}

void autocorrect() {

    showResult(
        spellChecker.autocorrect(getInput())
    );
}

void autocompleteWord() {

    showResult(
        spellChecker.autocomplete(getInput())
    );
}

void searchWord() {

    showResult(
        spellChecker.searchWord(getInput())
    );
}

// ==========================================
// CREATE GUI CONTROLS
// ==========================================

void createControls(HWND hwnd) {

    // TITLE

    HWND title = CreateWindowA(
        "STATIC",
        "Suffix Tree Spell Checker",
        WS_VISIBLE | WS_CHILD,
        40, 30, 700, 45,
        hwnd, NULL, NULL, NULL
    );

    SendMessageA(title, WM_SETFONT,
        (WPARAM)titleFont, TRUE);


    // SUBTITLE

    HWND subtitle = CreateWindowA(
        "STATIC",
        "Smart spelling assistance powered by data structures",
        WS_VISIBLE | WS_CHILD,
        42, 80, 700, 28,
        hwnd, NULL, NULL, NULL
    );

    SendMessageA(subtitle, WM_SETFONT,
        (WPARAM)subtitleFont, TRUE);


    // INPUT LABEL

    HWND inputLabel = CreateWindowA(
        "STATIC",
        "ENTER A WORD OR PREFIX",
        WS_VISIBLE | WS_CHILD,
        42, 140, 400, 25,
        hwnd, NULL, NULL, NULL
    );

    SendMessageA(inputLabel, WM_SETFONT,
        (WPARAM)labelFont, TRUE);


    // INPUT BOX

    inputBox = CreateWindowExA(
        WS_EX_CLIENTEDGE,
        "EDIT",
        "",
        WS_VISIBLE | WS_CHILD |
        ES_AUTOHSCROLL | WS_TABSTOP,
        40, 175, 720, 45,
        hwnd, NULL, NULL, NULL
    );

    SendMessageA(inputBox, WM_SETFONT,
        (WPARAM)normalFont, TRUE);


    // FIRST ROW BUTTONS

    HWND loadButton = CreateWindowA(
        "BUTTON",
        "Load Dictionary",
        WS_VISIBLE | WS_CHILD |
        WS_TABSTOP | BS_OWNERDRAW,
        40, 255, 225, 48,
        hwnd, (HMENU)ID_LOAD, NULL, NULL
    );

    HWND checkButton = CreateWindowA(
        "BUTTON",
        "Spell Check",
        WS_VISIBLE | WS_CHILD |
        WS_TABSTOP | BS_OWNERDRAW,
        287, 255, 225, 48,
        hwnd, (HMENU)ID_CHECK, NULL, NULL
    );

    HWND correctButton = CreateWindowA(
        "BUTTON",
        "Autocorrect",
        WS_VISIBLE | WS_CHILD |
        WS_TABSTOP | BS_OWNERDRAW,
        535, 255, 225, 48,
        hwnd, (HMENU)ID_CORRECT, NULL, NULL
    );


    // SECOND ROW BUTTONS

    HWND autoButton = CreateWindowA(
        "BUTTON",
        "Autocomplete",
        WS_VISIBLE | WS_CHILD |
        WS_TABSTOP | BS_OWNERDRAW,
        165, 320, 225, 48,
        hwnd, (HMENU)ID_AUTO, NULL, NULL
    );

    HWND searchButton = CreateWindowA(
        "BUTTON",
        "Substring Search",
        WS_VISIBLE | WS_CHILD |
        WS_TABSTOP | BS_OWNERDRAW,
        410, 320, 225, 48,
        hwnd, (HMENU)ID_SEARCH, NULL, NULL
    );


    // BUTTON FONTS

    SendMessageA(loadButton, WM_SETFONT,
        (WPARAM)buttonFont, TRUE);

    SendMessageA(checkButton, WM_SETFONT,
        (WPARAM)buttonFont, TRUE);

    SendMessageA(correctButton, WM_SETFONT,
        (WPARAM)buttonFont, TRUE);

    SendMessageA(autoButton, WM_SETFONT,
        (WPARAM)buttonFont, TRUE);

    SendMessageA(searchButton, WM_SETFONT,
        (WPARAM)buttonFont, TRUE);


    // RESULTS LABEL

    HWND resultsLabel = CreateWindowA(
        "STATIC",
        "RESULTS",
        WS_VISIBLE | WS_CHILD,
        42, 405, 400, 25,
        hwnd, NULL, NULL, NULL
    );

    SendMessageA(resultsLabel, WM_SETFONT,
        (WPARAM)labelFont, TRUE);


    // RICH EDIT RESULTS BOX

    outputBox = CreateWindowExA(
        WS_EX_CLIENTEDGE,
        "RICHEDIT50W",
        "Welcome!\r\n\r\nLoad your dictionary to get started.",
        WS_VISIBLE | WS_CHILD |
        ES_MULTILINE |
        ES_AUTOVSCROLL |
        WS_VSCROLL |
        ES_READONLY |
        ES_NOHIDESEL,
        40, 440, 720, 220,
        hwnd, NULL, GetModuleHandle(NULL), NULL
    );

    SendMessageA(outputBox, WM_SETFONT,
        (WPARAM)resultsFont, TRUE);

    SendMessageA(outputBox, EM_SETBKGNDCOLOR,
        0, RGB(255, 255, 255));

    SendMessageA(outputBox, EM_SETMARGINS,
        EC_LEFTMARGIN | EC_RIGHTMARGIN,
        MAKELONG(12, 12));
}

// ==========================================
// WINDOW PROCEDURE
// ==========================================

LRESULT CALLBACK WindowProcedure(
    HWND hwnd,
    UINT msg,
    WPARAM wp,
    LPARAM lp
) {

    switch (msg) {

    case WM_CREATE:

        // TITLE FONT

        titleFont = CreateFontA(
            34, 0, 0, 0, FW_BOLD,
            FALSE, FALSE, FALSE,
            DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS,
            CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_SWISS,
            "Segoe UI"
        );


        // SUBTITLE FONT

        subtitleFont = CreateFontA(
            18, 0, 0, 0, FW_NORMAL,
            FALSE, FALSE, FALSE,
            DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS,
            CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_SWISS,
            "Segoe UI"
        );


        // NORMAL FONT

        normalFont = CreateFontA(
            19, 0, 0, 0, FW_NORMAL,
            FALSE, FALSE, FALSE,
            DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS,
            CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_SWISS,
            "Segoe UI"
        );


        // BUTTON FONT

        buttonFont = CreateFontA(
            18, 0, 0, 0, FW_SEMIBOLD,
            FALSE, FALSE, FALSE,
            DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS,
            CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_SWISS,
            "Segoe UI"
        );


        // LABEL FONT

        labelFont = CreateFontA(
            16, 0, 0, 0, FW_BOLD,
            FALSE, FALSE, FALSE,
            DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS,
            CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_SWISS,
            "Segoe UI"
        );


        // RESULTS FONT

        resultsFont = CreateFontA(
            18, 0, 0, 0, FW_NORMAL,
            FALSE, FALSE, FALSE,
            DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS,
            CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_SWISS,
            "Segoe UI"
        );


        // BRUSHES

        backgroundBrush = CreateSolidBrush(backgroundColor);

        whiteBrush = CreateSolidBrush(RGB(255, 255, 255));


        // CREATE CONTROLS

        createControls(hwnd);

        break;


        // BACKGROUND

    case WM_ERASEBKGND: {

        RECT rect;

        GetClientRect(hwnd, &rect);

        FillRect(
            (HDC)wp,
            &rect,
            backgroundBrush
        );

        return 1;
    }


                      // STATIC TEXT

    case WM_CTLCOLORSTATIC: {

        HDC hdc = (HDC)wp;

        SetTextColor(hdc, textColor);

        SetBkMode(hdc, TRANSPARENT);

        return (LRESULT)backgroundBrush;
    }


                          // EDIT CONTROLS

    case WM_CTLCOLOREDIT: {

        HDC hdc = (HDC)wp;

        SetTextColor(hdc, RGB(30, 40, 60));

        SetBkColor(hdc, RGB(255, 255, 255));

        return (LRESULT)whiteBrush;
    }


                        // RICH EDIT COLORS

    case WM_CTLCOLOREDIT + 100: {
        break;
    }


                              // BUTTON DESIGN

    case WM_DRAWITEM: {

        DRAWITEMSTRUCT* dis =
            (DRAWITEMSTRUCT*)lp;

        if (dis->CtlType == ODT_BUTTON) {

            HDC hdc = dis->hDC;

            RECT rect = dis->rcItem;

            bool pressed =
                (dis->itemState & ODS_SELECTED);

            COLORREF color =
                (dis->CtlID == ID_LOAD)
                ? accentColor
                : buttonColor;

            if (pressed)
                color = RGB(35, 85, 170);

            HBRUSH buttonBrush =
                CreateSolidBrush(color);

            HPEN buttonPen =
                CreatePen(PS_SOLID, 1, color);

            HBRUSH oldBrush =
                (HBRUSH)SelectObject(hdc, buttonBrush);

            HPEN oldPen =
                (HPEN)SelectObject(hdc, buttonPen);

            RoundRect(
                hdc,
                rect.left + 2,
                rect.top + 2,
                rect.right - 2,
                rect.bottom - 2,
                12,
                12
            );

            SelectObject(hdc, oldBrush);
            SelectObject(hdc, oldPen);

            DeleteObject(buttonBrush);
            DeleteObject(buttonPen);


            // BUTTON TEXT

            char buttonText[100] = {};

            GetWindowTextA(
                dis->hwndItem,
                buttonText,
                sizeof(buttonText)
            );

            SetBkMode(hdc, TRANSPARENT);

            SetTextColor(hdc, RGB(255, 255, 255));

            SelectObject(hdc, buttonFont);

            DrawTextA(
                hdc,
                buttonText,
                -1,
                &rect,
                DT_CENTER | DT_VCENTER | DT_SINGLELINE
            );

            return TRUE;
        }

        break;
    }


                    // BUTTON ACTIONS

    case WM_COMMAND:

        switch (LOWORD(wp)) {

        case ID_LOAD:
            loadDictionary();
            break;

        case ID_CHECK:
            checkSpelling();
            break;

        case ID_CORRECT:
            autocorrect();
            break;

        case ID_AUTO:
            autocompleteWord();
            break;

        case ID_SEARCH:
            searchWord();
            break;
        }

        break;


        // CLEANUP

    case WM_DESTROY:

        DeleteObject(titleFont);
        DeleteObject(subtitleFont);
        DeleteObject(normalFont);
        DeleteObject(buttonFont);
        DeleteObject(labelFont);
        DeleteObject(resultsFont);

        DeleteObject(backgroundBrush);
        DeleteObject(whiteBrush);

        PostQuitMessage(0);

        break;


    default:

        return DefWindowProcA(
            hwnd, msg, wp, lp
        );
    }

    return 0;
}

// ==========================================
// MAIN GUI ENTRY POINT
// ==========================================

int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE,
    LPSTR,
    int nCmdShow
) {

    // LOAD RICH EDIT LIBRARY

    HMODULE richEditModule =
        LoadLibraryA("Msftedit.dll");

    if (!richEditModule)
        return 1;


    const char CLASS_NAME[] =
        "SuffixTreeSpellCheckerWindow";

    WNDCLASSA wc = {};

    wc.lpfnWndProc = WindowProcedure;

    wc.hInstance = hInstance;

    wc.lpszClassName = CLASS_NAME;

    wc.hCursor = LoadCursor(NULL, IDC_ARROW);

    wc.hbrBackground = NULL;

    if (!RegisterClassA(&wc)) {
        FreeLibrary(richEditModule);
        return 1;
    }


    // CREATE WINDOW

    HWND hwnd = CreateWindowA(
        CLASS_NAME,
        "Suffix Tree Spell Checker",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        820,
        750,
        NULL,
        NULL,
        hInstance,
        NULL
    );

    if (!hwnd) {
        FreeLibrary(richEditModule);
        return 1;
    }


    ShowWindow(hwnd, nCmdShow);

    UpdateWindow(hwnd);


    // MESSAGE LOOP

    MSG msg = {};

    while (GetMessageA(&msg, NULL, 0, 0) > 0) {

        TranslateMessage(&msg);

        DispatchMessageA(&msg);
    }

    FreeLibrary(richEditModule);

    return static_cast<int>(msg.wParam);
}
