#include "function.hpp"

HWND hWnd;
ULONG_PTR gdiplusToken;
GdiplusStartupInput gdiplusStartupInput;
int gwidth = 90, gheight = 25;  // 窗口大小

void UpdateWindowContent(HDC hdc, int width, int height) {
    Graphics graphics(hdc);
    graphics.SetSmoothingMode(SmoothingModeAntiAlias);

    graphics.Clear(Color(150, 50, 50, 50)); // argb

    // 字体
    FontFamily fontFamily(L"Segoe UI");
    Font font(&fontFamily, 18, FontStyleRegular, UnitPixel);    // 数字为字体大小
    SolidBrush brush(Color(255, 255, 255, 255));
    StringFormat format;
    format.SetAlignment(StringAlignmentCenter);
    format.SetLineAlignment(StringAlignmentCenter); // 垂直居中

    // 时间
    GetTime getTime;
    std::string timeStr = getTime.time();
    int wideStrLen = MultiByteToWideChar(CP_ACP, 0, timeStr.c_str(), -1, nullptr, 0);
    std::vector<wchar_t> wideBuffer(wideStrLen);
    MultiByteToWideChar(CP_ACP, 0, timeStr.c_str(), -1, wideBuffer.data(), wideStrLen);

    graphics.DrawString(wideBuffer.data(), -1, &font,
        RectF(0, 0, (REAL)width, (REAL)height), &format, &brush);
}

// 更新分层窗口
BOOL UpdateWindows(HDC hdcMem, int width, int height) {
    HDC hdcScreen = GetDC(NULL);
    POINT ptSrc = { 0, 0 };
    SIZE sizeWnd = { width, height };
    RECT rc;
    GetWindowRect(hWnd, &rc);
    POINT ptWinPos = { rc.left, rc.top };
    BLENDFUNCTION blend = { 0 };
    blend.BlendOp = AC_SRC_OVER;
    blend.SourceConstantAlpha = 255;    // 透明度
    blend.AlphaFormat = AC_SRC_ALPHA;

    UpdateLayeredWindow(hWnd, hdcScreen, &ptWinPos, &sizeWnd, hdcMem, &ptSrc, 0, &blend, ULW_ALPHA);
    ReleaseDC(NULL, hdcScreen);
    return TRUE;
}

void SetTransparent(HWND hwnd, BOOL transparent) {
    LONG exStyle = GetWindowLong(hwnd, GWL_EXSTYLE);
    if (transparent) {
        SetWindowLong(hwnd, GWL_EXSTYLE, exStyle | WS_EX_LAYERED | WS_EX_TRANSPARENT);
    }
    else {
        SetWindowLong(hwnd, GWL_EXSTYLE, (exStyle | WS_EX_LAYERED) & ~WS_EX_TRANSPARENT);
    }
    SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
}

// 窗口
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    static HDC hdcMem;
    static HBITMAP hbmMem;
    static int width = gwidth, height = gheight;

    switch (uMsg) {
    case WM_CREATE: {
        HDC hdcScreen = GetDC(hwnd);
        hdcMem = CreateCompatibleDC(hdcScreen);
        hbmMem = CreateCompatibleBitmap(hdcScreen, width, height);
        SelectObject(hdcMem, hbmMem);
        ReleaseDC(hwnd, hdcScreen);


        // 先画一次内容
        UpdateWindowContent(hdcMem, width, height);
        UpdateWindows(hdcMem, width, height);

        SetTimer(hwnd, 1, 500, NULL);
        return 0;
    }
    case WM_TIMER: {
        // 绘制内容
        UpdateWindowContent(hdcMem, width, height);
        // 更新窗口
        UpdateWindows(hdcMem, width, height);
        return 0;
    }
    case WM_DESTROY:
        KillTimer(hwnd, 1);
        DeleteDC(hdcMem);
        DeleteObject(hbmMem);
        PostQuitMessage(0);
        return 0;
    case WM_NCHITTEST: {
        LRESULT hit = DefWindowProc(hwnd, uMsg, wParam, lParam);
        if (hit == HTCLIENT) {
            return HTCAPTION; // 允许拖动窗口
        }
        return hit;
    }
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

// 多语言处理
static const wchar_t* UIlanguage(int languageID, const wchar_t* word) {
    if (word == L"是否启动时间显示？") {
        switch(languageID) {
        case 0x0804:    // 中文
            return word;
        case 0x0411:    // 日本語
            return L"時間表示を開始しますか？";
        default:    // English
            return L"Should the startup time be displayed?";
        }
    }
    else if (word == L"提示") {
        switch (languageID) {
        case 0x0804:    // 中文
            return word;
        case 0x0411:    // 日本語
            return L"提示";
        default:    // English
            return L"Tip";
        }
    }
    else {
        return NULL;
    }
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int) {
    const wchar_t* info;
    const wchar_t* title;

    info = UIlanguage(GetUserDefaultUILanguage(), L"是否启动时间显示？");
    title = UIlanguage(GetUserDefaultUILanguage(), L"提示");

    // 用于提示并确认是否显示时间
    if (MessageBox(NULL, info, title, MB_YESNO|MB_ICONQUESTION) == IDNO) {
        return 0;
    }

	GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);

	WNDCLASSEX wcx = { sizeof(WNDCLASSEX) };
	wcx.style = CS_HREDRAW | CS_VREDRAW;
	wcx.lpfnWndProc = WindowProc;
    wcx.hInstance = hInstance;
    wcx.hCursor = LoadCursor(NULL, IDC_ARROW);
    wcx.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcx.lpszClassName = L"TimeFloatWindow";
    RegisterClassEx(&wcx);

    // 创建窗口
    hWnd = CreateWindowEx(
        WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_TRANSPARENT,
        L"TimeFloatWindow",
        NULL,
        WS_POPUP | WS_VISIBLE,
        0, 0,
        gwidth, gheight,
        NULL, NULL, hInstance, NULL
    );

    if (!hWnd) {
        return 1;
    }

    // 消息循环
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    // 清理 GDI+
    GdiplusShutdown(gdiplusToken);
    return 0;
}
