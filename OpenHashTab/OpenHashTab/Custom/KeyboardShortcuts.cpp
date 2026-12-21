// OpenHashTabX custom shortcuts (GPL-3.0-or-later).
#include "KeyboardShortcuts.h"
#include "../Resource.h"
#include <commctrl.h>
#include <cwchar>

namespace custom {
namespace {
constexpr UINT_PTR kShortcutId = 0x4F485458;
bool IsTextOrCombo(HWND hwnd, HWND dialog) {
  const auto combo = GetDlgItem(dialog, IDC_COMBO_EXPORT);
  if (combo && SendMessageW(combo, CB_GETDROPPEDSTATE, 0, 0))
    return true;
  for (auto parent = hwnd; parent && parent != dialog; parent = GetParent(parent)) {
    if (parent == combo)
      return true;
    wchar_t name[64]{};
    if (GetClassNameW(parent, name, 64) && _wcsicmp(name, L"Edit") == 0)
      return true;
  }
  return false;
}

LRESULT CALLBACK ShortcutProc(HWND hwnd, UINT msg, WPARAM key, LPARAM flags,
                              UINT_PTR id, DWORD_PTR ref) {
  const auto dialog = reinterpret_cast<HWND>(ref);
  if (msg == WM_NCDESTROY)
    RemoveWindowSubclass(hwnd, ShortcutProc, id);

  if (msg == WM_KEYDOWN && (key == 'E' || key == 'C')
      && !(GetKeyState(VK_CONTROL) & 0x8000)
      && !(GetKeyState(VK_MENU) & 0x8000)
      && !(GetKeyState(VK_SHIFT) & 0x8000)
      && !(GetKeyState(VK_LWIN) & 0x8000)
      && !(GetKeyState(VK_RWIN) & 0x8000)
      && !IsTextOrCombo(hwnd, dialog)) {
    if (!(static_cast<ULONG_PTR>(flags) & (1ull << 30))) {
      const auto button = GetDlgItem(dialog, key == 'E' ? IDC_BUTTON_EXPORT : IDC_BUTTON_CLIPBOARD);
      if (button && IsWindowEnabled(button))
        PostMessageW(dialog, WM_COMMAND,
                     MAKEWPARAM(GetDlgCtrlID(button), BN_CLICKED),
                     reinterpret_cast<LPARAM>(button));
    }
    return 0;
  }
  // TranslateMessage may already have queued a character for a handled key.
  if (msg == WM_CHAR && (key == 'e' || key == 'c' || key == 'E' || key == 'C')
      && !(GetKeyState(VK_CONTROL) & 0x8000)
      && !(GetKeyState(VK_MENU) & 0x8000)
      && !(GetKeyState(VK_SHIFT) & 0x8000)
      && !IsTextOrCombo(hwnd, dialog))
    return 0;

  return DefSubclassProc(hwnd, msg, key, flags);
}

BOOL CALLBACK InstallChild(HWND child, LPARAM ref) {
  SetWindowSubclass(child, ShortcutProc, kShortcutId, static_cast<DWORD_PTR>(ref));
  return TRUE;
}
}

void InstallKeyboardShortcuts(HWND dialog) {
  SetWindowSubclass(dialog, ShortcutProc, kShortcutId, reinterpret_cast<DWORD_PTR>(dialog));
  EnumChildWindows(dialog, InstallChild, reinterpret_cast<LPARAM>(dialog));
}

std::wstring HashesMenuText(const wchar_t* original) {
  // Remove existing mnemonic markers, preserving escaped literal ampersands.
  std::wstring text;
  for (const wchar_t* ch = original; *ch; ++ch) {
    if (*ch == L'&' && ch[1] != L'&')
      continue;
    text += *ch;
    if (*ch == L'&' && ch[1] == L'&')
      text += *++ch;
  }
  return text + L" (&F)";
}
}
