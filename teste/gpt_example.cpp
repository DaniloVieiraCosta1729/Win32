#include <windows.h>
#include <gdiplus.h>

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "gdiplus.lib")

// Função que desenha e aplica a transparência real por pixel na janela
void DesenharJanelaTransparente(HWND hwnd, int largura, int altura) {
    HDC hdcTela = GetDC(NULL);
    HDC hdcMemoria = CreateCompatibleDC(hdcTela);

    // 1. Cria um DIB (Bitmap) de 32 bits (ARGB)
    BITMAPINFO bmi = { 0 };
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = largura;
    bmi.bmiHeader.biHeight = -altura; // Negativo = origem no topo esquerdo
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* pBits = NULL;
    HBITMAP hBitmap = CreateDIBSection(hdcMemoria, &bmi, DIB_RGB_COLORS, &pBits, NULL, 0);
    HBITMAP hOldBitmap = (HBITMAP)SelectObject(hdcMemoria, hBitmap);

    // 2. Desenha usando GDI+ (que respeita o canal Alfa, diferente da GDI pura)
    {
        Gdiplus::Graphics graphics(hdcMemoria);
        graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);

        // Limpa tudo com Alfa = 0 (100% transparente / invisível)
        graphics.Clear(Gdiplus::Color(0, 0, 0, 0));

        // Desenha um fundo azul arredondado semitransparente (Alfa = 150)
        Gdiplus::SolidBrush pincelFundo(Gdiplus::Color(150, 0, 120, 215));
        graphics.FillRectangle(&pincelFundo, 20, 20, largura - 40, altura - 40);

        // Desenha um círculo vermelho 100% opaco (Alfa = 255) no centro
        Gdiplus::SolidBrush pincelCirculo(Gdiplus::Color(255, 230, 50, 50));
        graphics.FillEllipse(&pincelCirculo, (largura / 2) - 50, (altura / 2) - 50, 100, 100);
    }

    // 3. Entrega o bitmap transparente para o compositor do Windows 11 (DWM)
    POINT ptOrigem = { 0, 0 };
    SIZE tamanhoJanela = { largura, altura };
    BLENDFUNCTION blend = { 0 };
    blend.BlendOp = AC_SRC_OVER;
    blend.SourceConstantAlpha = 255; // Usa o alfa individual de cada pixel
    blend.AlphaFormat = AC_SRC_ALPHA; // Essencial: ativa o canal alfa

    UpdateLayeredWindow(hwnd, hdcTela, NULL, &tamanhoJanela, hdcMemoria, &ptOrigem, 0, &blend, ULW_ALPHA);

    // Limpeza de recursos
    SelectObject(hdcMemoria, hOldBitmap);
    DeleteObject(hBitmap);
    DeleteDC(hdcMemoria);
    ReleaseDC(NULL, hdcTela);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_NCHITTEST:
        // Permite arrastar a janela clicando em qualquer parte visível dela
        return HTCAPTION;

    case WM_KEYDOWN:
        // Fecha ao apertar ESC
        if (wParam == VK_ESCAPE) DestroyWindow(hwnd);
        return 0;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow) {
    // Inicializa o GDI+ (nativo do Windows desde o XP)
    Gdiplus::GdiplusStartupInput gdiplusStartupInput;
    ULONG_PTR gdiplusToken;
    Gdiplus::GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);

    WNDCLASSEXW wc = { 0 };
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.lpszClassName = L"ClasseJanelaRealmenteTransparente";
    RegisterClassExW(&wc);

    int largura = 400;
    int altura = 300;

    // WS_POPUP remove a barra de título e bordas opacas do Windows
    // WS_EX_LAYERED habilita o UpdateLayeredWindow
    HWND hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOPMOST,
        wc.lpszClassName,
        L"Teste Transparencia Win11",
        WS_POPUP,
        300, 200, largura, altura,
        NULL, NULL, hInstance, NULL
    );

    // Desenha o conteúdo transparente antes de exibir
    DesenharJanelaTransparente(hwnd, largura, altura);
    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    Gdiplus::GdiplusShutdown(gdiplusToken);
    return (int)msg.wParam;
}
