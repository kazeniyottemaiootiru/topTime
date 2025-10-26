#ifndef _FUNCTION_HPP_
#define _FUNCTION_HPP_

#include <windows.h>
#include <gdiplus.h>
#include <iomanip>
#include <string>
#include <locale>
#include <codecvt>
#include <vector>
#include <sstream>
#include <format>
#pragma comment(lib,"gdiplus.lib")
#include "getTime.hpp"

#ifndef GET_X_LPARAM
#define GET_X_LPARAM(lp) ((int)(short)LOWORD(lp))
#endif

#ifndef GET_Y_LPARAM
#define GET_Y_LPARAM(lp) ((int)(short)HIWORD(lp))
#endif

using namespace Gdiplus;

void UpdateWindowContent(HDC hdc, int width, int height);
BOOL UpdateWindows(HDC hdcMem, int width, int height);
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
static const wchar_t* UIlanguage(int languageID, const wchar_t* word);

#endif