// OpenHashTabX custom shortcuts (GPL-3.0-or-later).
#pragma once
#include <WindowsSupport.h>
#include <string>

namespace custom {
void InstallKeyboardShortcuts(HWND dialog);
std::wstring HashesMenuText(const wchar_t* original);
}
