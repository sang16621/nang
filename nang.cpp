#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#define _WIN32_WINNT 0x0601
#include <windows.h>
#include <commctrl.h>
#include <thread>
#include <vector>
#include <set>
#include <mutex>
#include <atomic>
#include <chrono>
#include <queue>
#include <fstream>
#include <string>
#include <algorithm>
#include <map>
#include <functional>
#include <sstream>
#include <condition_variable>
#include <tlhelp32.h>
#include <unordered_map>
#include "resource.h"
#pragma comment(lib, "comctl32.lib")
#define WM_UPDATE_CHECKBOX_STATE (WM_USER + 10)
#define WM_UPDATE_POPUP_BG (WM_USER + 11)
#define GAME_MEMORY_FLAG_OFFSET 0xF409F0
#define GAME_CHAT_FLAG_OFFSET 0x28F828
#define GAME_CHARACTER_NAME_OFFSET 0x2DF3B0

void PositionToolWindowNextToGame(HWND toolHwnd, HWND gameHwnd);
void PostMouseMoveToClientPos(HWND hwnd, int x, int y);
void MoveMouseToClientPos(HWND hwnd, int x, int y);
void LoadConfig(const std::string& filename);

std::string trim(const std::string& str);

LRESULT CALLBACK WindowSelectPopupProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
bool ParsePoint(const std::string& s, POINT& p) {
    if (s.empty()) return false;
    
    size_t comma_pos = s.find(',');
    if (comma_pos == std::string::npos || comma_pos == 0 || comma_pos == s.length() - 1) return false;
    
    try {
        p.x = std::stol(s.substr(0, comma_pos));
        p.y = std::stol(s.substr(comma_pos + 1));
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

bool ParseRect(const std::string& s, RECT& r) {
    if (s.empty()) return false;
    
    std::vector<long> values;
    values.reserve(4); 
    
    std::string current;
    std::istringstream ss(s);
    
    while (std::getline(ss, current, ',')) {
        try {
            values.push_back(std::stol(trim(current)));
        } catch (const std::exception&) { 
            return false; 
        }
    }
    
    if (values.size() != 4) return false;
    
    r = {values[0], values[1], values[2], values[3]};
    return true;
}

std::string trim(const std::string& str) {
    if (str.empty()) return "";
    
    static const std::string whitespace = " \t\r\n";
    
    const auto strBegin = str.find_first_not_of(whitespace);
    if (strBegin == std::string::npos) return "";
    
    const auto strEnd = str.find_last_not_of(whitespace);
    const auto strRange = strEnd - strBegin + 1;
    
    return str.substr(strBegin, strRange);
}

bool ParseColor(const std::string& s, COLORREF& color) {
    if (s.empty()) return false;
    
    std::vector<int> values;
    values.reserve(3);
    
    std::string current;
    std::istringstream ss(s);
    
    while (std::getline(ss, current, ',')) {
        try {
            int val = std::stoi(trim(current));
            if (val < 0 || val > 255) return false;
            values.push_back(val);
        } catch (const std::exception&) { 
            return false; 
        }
    }
    
    if (values.size() != 3) return false;
    
    color = RGB(values[0], values[1], values[2]);
    return true;
}
void SaveConfig(const std::string& filename);
void UpdateHotkeyMap();
DWORD StringToVk(const std::string& key);
LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam);
void ActionTBN();
void ActionBomMau();
void ActionDame();
void ActionDHT();
void ActionTuVao(POINT target_pos1_offset, POINT target_pos2);
void ActionTuVao3h();
void ActionTuVao6h();
void ActionTuVao9h();
void ActionBatX1();
void ActionNhayGoc();
void ActionXoayChuotAuto();
bool FindBestContour(HWND hwnd, COLORREF color_to_find, int min_size, POINT search_center, POINT& best_contour_top_left);
std::wstring VLTKGameToUnicode(const std::string& input);