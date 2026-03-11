#include <cstdio>
#include	<windows.h>
#include <shellapi.h>
#define ID_BUTTON 2137
#define IDI_MYICON 1

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, PSTR, int nWinMode) {
   char szWinName[]  = "runner";
   char szAppTitle[] = "Runner - dummy executable";
   HWND hwnd;
   MSG msg;
   WNDCLASS wc;

   wc.hInstance     = hInstance;
   wc.lpszClassName = szWinName;
   wc.lpfnWndProc   = WndProc;
   wc.style         = 0;
   wc.hIcon         = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_MYICON));
   wc.hCursor       = LoadCursor(nullptr, IDC_ARROW);
   wc.lpszMenuName  = nullptr;
   wc.cbClsExtra    = 0;
   wc.cbWndExtra    = 0;
   wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);

   if (RegisterClass(&wc) == 0) {
      MessageBox(NULL, "Couldn't Register the Window Class!", "ERROR", MB_OK | MB_ICONERROR);
      return 0;
   }

   hwnd = CreateWindow(szWinName,
                        szAppTitle,
                        WS_OVERLAPPEDWINDOW,
                        CW_USEDEFAULT,
                        CW_USEDEFAULT,
                        365,
                        200,
                        nullptr,
                        nullptr,
                        hInstance,
                        nullptr);

   if (hwnd == nullptr) {
      MessageBox(nullptr, "Couldn't Create the Main Window!", "ERROR", MB_OK | MB_ICONERROR);
      return 0;
   }

   // Button
   CreateWindowEx(0,
      "BUTTON",
      "GitHub Source",
      WS_CHILD | WS_VISIBLE,
      0,
      0,
      150,
      30,
      hwnd,
      reinterpret_cast<HMENU>(ID_BUTTON),
      hInstance,
      nullptr
      );

   ShowWindow(hwnd, nWinMode);
   UpdateWindow(hwnd);

   while (GetMessage(&msg, nullptr, 0, 0)) {
      TranslateMessage(&msg);
      DispatchMessage(&msg);
   }

   return msg.wParam;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
   int clientW = LOWORD(lParam);
   int clientH = HIWORD(lParam);
   switch(message) {
      case WM_SIZE: {
         int btnW = 150, btnH = 30, margin = 20;
         HWND hBtn = GetDlgItem(hwnd, ID_BUTTON);
         SetWindowPos(hBtn, nullptr,
            clientW - btnW - margin,
            clientH - btnH - margin,
            btnW, btnH,
            SWP_NOZORDER);
         break;
      }
      case WM_PAINT: {
         PAINTSTRUCT ps;
         HDC hdc = BeginPaint(hwnd, &ps);
         SetBkMode(hdc, TRANSPARENT);
         SetTextColor(hdc, RGB(0, 0, 0));
         TextOut(hdc, 10, 10, "Hello there.", 13);
         TextOut(hdc, 10, 30, "This program is part of the DCQuestCompleter.", 45);
         TextOut(hdc, 10, 60, "Thanks for using my app!", 24);
         EndPaint(hwnd, &ps);
         break;
      }
      case WM_COMMAND: {
         int wmId = LOWORD(wParam);

         if (wmId == ID_BUTTON) {
            ShellExecute(
                nullptr,
                "open",
                "https://www.github.com/wardiusz/DCQuestCompleter",
                nullptr,
                nullptr,
                SW_SHOWNORMAL
            );
         }
         break;
      }
      case WM_CLOSE:
         DestroyWindow(hwnd);
         break;
      case WM_DESTROY:
         PostQuitMessage(0);
         return 0;
      default:
         return DefWindowProc( hwnd, message, wParam, lParam );
   }

   return 0;
}