#include <windows.h>
#include <vector>
#include <cstdlib>
#include <ctime>


#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

struct Heart
{
    float x, y;
    float vx, vy;
    int life;
};

std::vector<Heart> hearts;

POINT emitter;
HFONT heartFont;

LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_CREATE:
    {
        srand((unsigned int)time(nullptr));

        emitter.x = GetSystemMetrics(SM_CXSCREEN) - 150;
        emitter.y = GetSystemMetrics(SM_CYSCREEN) - 150;

        heartFont = CreateFontW(
            28, 0, 0, 0,
            FW_BOLD,
            FALSE, FALSE, FALSE,
            DEFAULT_CHARSET,
            OUT_OUTLINE_PRECIS,
            CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY,
            VARIABLE_PITCH,
            L"Segoe UI"
        );

        SetTimer(hWnd, 1, 16, NULL);
        return 0;
    }

    case WM_TIMER:
    {
        // Emit new hearts
        for (int i = 0; i < 3; i++)
        {
            Heart h;
            h.x = (float)emitter.x;
            h.y = (float)emitter.y;
            h.vx = (rand() % 20 - 10) / 10.0f;
            h.vy = -(rand() % 30 + 10) / 10.0f;
            h.life = 50;
            hearts.push_back(h);
        }

        // Update hearts
        for (auto& h : hearts)
        {
            h.x += h.vx;
            h.y += h.vy;
            h.life--;
        }

        // Remove dead hearts
        hearts.erase(
            std::remove_if(hearts.begin(), hearts.end(),
                [](const Heart& h) { return h.life <= 0; }),
            hearts.end()
        );

        InvalidateRect(hWnd, NULL, FALSE);
        return 0;
    }

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);

        // Clear the window with transparent color (black = transparent)
        RECT rc;
        GetClientRect(hWnd, &rc);
        HBRUSH clearBrush = CreateSolidBrush(RGB(0, 0, 0));
        FillRect(hdc, &rc, clearBrush);
        DeleteObject(clearBrush);

        // Draw hearts
        SelectObject(hdc, heartFont);
        SetBkMode(hdc, TRANSPARENT);

        for (auto& h : hearts)
        {
            int alpha = h.life * 2;
            if (alpha > 255) alpha = 255;

            // Set text color (ignore alpha for GDI, optional: fade with RGB)
            SetTextColor(hdc, RGB(255, 50 + h.life / 2, 100 + h.life / 2));
            TextOutW(hdc, (int)h.x, (int)h.y, L"\u2665", 1);
        }

        EndPaint(hWnd, &ps);
        return 0;
    }


    case WM_DESTROY:
        DeleteObject(heartFont);
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProc(hWnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int)
{
    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"HeartFlowOverlay";
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);

    RegisterClassW(&wc);

    HWND hWnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST,
        wc.lpszClassName,
        L"",
        WS_POPUP,
        0, 0,
        GetSystemMetrics(SM_CXSCREEN),
        GetSystemMetrics(SM_CYSCREEN),
        NULL, NULL, hInstance, NULL
    );

    // Black is transparent
    SetLayeredWindowAttributes(hWnd, RGB(0, 0, 0), 0, LWA_COLORKEY);

    ShowWindow(hWnd, SW_SHOW);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}
