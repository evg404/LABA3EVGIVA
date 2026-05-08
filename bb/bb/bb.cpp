#include <windows.h>

HBITMAP hBmp;
int w, h;
HDC hdcMem;

// Гистограмма
void DrawMySpec(HDC hdc, int x, int y, HDC src) {
    int gist[256] = { 0 };
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            gist[GetRValue(GetPixel(src, j, i))]++;
        }
    }
    int maxV = 1;
    for (int i = 0; i < 256; i++) if (gist[i] > maxV) maxV = gist[i];

    for (int i = 0; i < 256; i++) {
        int lineH = (gist[i] * 50) / maxV;
        MoveToEx(hdc, x + i, y + 50, NULL);
        LineTo(hdc, x + i, y + 50 - lineH);
    }
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_CREATE) {
        hBmp = (HBITMAP)LoadImage(NULL, L"priora2.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
        BITMAP bm;
        GetObject(hBmp, sizeof(bm), &bm);
        w = bm.bmWidth; h = bm.bmHeight;
        if (w > 250) { h = h * 250 / w; w = 250; }

        HDC hdc = GetDC(hwnd);
        hdcMem = CreateCompatibleDC(hdc);
        HBITMAP hBmp2 = CreateCompatibleBitmap(hdc, w, h);
        SelectObject(hdcMem, hBmp2);
        HDC hdcF = CreateCompatibleDC(hdc);
        SelectObject(hdcF, hBmp);
        StretchBlt(hdcMem, 0, 0, w, h, hdcF, 0, 0, bm.bmWidth, bm.bmHeight, SRCCOPY);
        DeleteDC(hdcF);
        ReleaseDC(hwnd, hdc);
    }

    if (msg == WM_PAINT) {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);

        // Оригинал
        BitBlt(hdc, 10, 30, w, h, hdcMem, 0, 0, SRCCOPY);
        DrawMySpec(hdc, 10, 40 + h, hdcMem);

        // Задание 4 (Яркость)
        HDC hdc4 = CreateCompatibleDC(hdc);
        HBITMAP hBmp4 = CreateCompatibleBitmap(hdc, w, h);
        SelectObject(hdc4, hBmp4);
        for (int y = 0; y < h; y++) {
            for (int x = 0; x < w; x++) {
                COLORREF c = GetPixel(hdcMem, x, y);
                int r = (int)(GetRValue(c) * 1.3) % 255;
                int g = (int)(GetGValue(c) * 1.3) % 255;
                int b = (int)(GetBValue(c) * 1.3) % 255;
                SetPixel(hdc4, x, y, RGB(r, g, b));
            }
        }
        BitBlt(hdc, 20 + w, 30, w, h, hdc4, 0, 0, SRCCOPY);
        DrawMySpec(hdc, 20 + w, 40 + h, hdc4);

        // Задание 7 (Фильтр)
        HDC hdc7 = CreateCompatibleDC(hdc);
        HBITMAP hBmp7 = CreateCompatibleBitmap(hdc, w, h);
        SelectObject(hdc7, hBmp7);
        for (int y = 0; y < h; y++) {
            for (int x = 0; x < w; x++) {
                COLORREF c = GetPixel(hdcMem, x, y);
                int gr = (GetRValue(c) + GetGValue(c) + GetBValue(c)) / 3;
                SetPixel(hdc7, x, y, RGB(gr, gr, gr));
            }
        }
        int m[3][3] = { {1,2,1}, {2,4,2}, {1,2,1} };
        for (int y = 1; y < h - 1; y++) {
            for (int x = 1; x < w - 1; x++) {
                int s = 0;
                for (int i = 0; i < 3; i++)
                    for (int j = 0; j < 3; j++)
                        s += GetRValue(GetPixel(hdc7, x + j - 1, y + i - 1)) * m[i][j];
                int res = s / 16;
                SetPixel(hdc7, x, y, RGB(res, res, res));
            }
        }
        BitBlt(hdc, 30 + w * 2, 30, w, h, hdc7, 0, 0, SRCCOPY);
        DrawMySpec(hdc, 30 + w * 2, 40 + h, hdc7);

        DeleteDC(hdc4); DeleteObject(hBmp4);
        DeleteDC(hdc7); DeleteObject(hBmp7);
        EndPaint(hwnd, &ps);
    }

    if (msg == WM_DESTROY) PostQuitMessage(0);
    return DefWindowProc(hwnd, msg, wp, lp);
}

int WINAPI WinMain(HINSTANCE hI, HINSTANCE, LPSTR, int) {
    WNDCLASS wc = { 0 };
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hI;
    wc.lpszClassName = L"L4";
    wc.hbrBackground = (HBRUSH)7;
    RegisterClass(&wc);
    CreateWindow(L"L4", L"Lab 4", WS_OVERLAPPEDWINDOW | WS_VISIBLE, 50, 50, 850, 500, 0, 0, hI, 0);
    MSG msg;
    while (GetMessage(&msg, 0, 0, 0)) DispatchMessage(&msg);
    return 0;
}
