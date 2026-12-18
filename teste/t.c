#include <windows.h>

typedef struct {
    int cxLeftWidth, cxRightWidth, cyTopHeight, cyBottomHeight;
} MY_MARGINS;

typedef HRESULT (WINAPI *PFN_DwmExtendFrameIntoClientArea)(HWND, const MY_MARGINS*);
typedef HRESULT (WINAPI *PFN_DwmSetWindowAttribute)(HWND, DWORD, LPCVOID, DWORD);

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_PAINT) {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);

        // Preenche o fundo com Alpha = 0 (preto transparente ARGB)
        // O DWM usa o canal Alpha=0 como janela para o efeito Acrylic!
        HBRUSH hBrush = (HBRUSH)GetStockObject(BLACK_BRUSH);
        FillRect(hdc, &ps.rcPaint, hBrush);

        // Desenha um texto branco opaco por cima do acrílico
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, RGB(255, 255, 255));
        RECT rc = { 20, 20, 460, 100 };
        DrawTextW(hdc, L"Janela Win32 com DWM Acrylic + Alpha!", -1, &rc, DT_LEFT);

        EndPaint(hwnd, &ps);
        return 0;
    }
    if (msg == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR cmd, int show) {
    WNDCLASSW wc = {0};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = L"TesteDwmAlpha";
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    RegisterClassW(&wc);

    HWND hwnd = CreateWindowExW(
        0, L"TesteDwmAlpha", L"Teste Alpha + Acrylic",
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        CW_USEDEFAULT, CW_USEDEFAULT, 500, 300,
        NULL, NULL, hInst, NULL
    );

    HMODULE hDwm = LoadLibraryW(L"dwmapi.dll");
    if (hDwm) {
        PFN_DwmExtendFrameIntoClientArea pExtend =
            (PFN_DwmExtendFrameIntoClientArea)GetProcAddress(hDwm, "DwmExtendFrameIntoClientArea");
        PFN_DwmSetWindowAttribute pSetAttr =
            (PFN_DwmSetWindowAttribute)GetProcAddress(hDwm, "DwmSetWindowAttribute");

        // 1. Estende o vidro/alpha para toda a área cliente
        MY_MARGINS margins = { -1, -1, -1, -1 };
        pExtend(hwnd, &margins);

        // 2. Ativa o Acrylic (3 = DWMSBT_TRANSIENTWINDOW)
        int backdrop = 3;
        pSetAttr(hwnd, 38, &backdrop, sizeof(backdrop));
    }

    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return 0;
}
