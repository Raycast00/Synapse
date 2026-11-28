#pragma once
#include "imgui.h"
#include <cfloat>

namespace Glass { namespace Icons {

enum class Font { Menu, ESP };

struct State { ImFont* menu = nullptr; ImFont* esp = nullptr; };
inline State& Get() { static State s; return s; }

inline void Init(const void* menu_data, int menu_size, float menu_px,
                  const void* esp_data,  int esp_size,  float esp_px)
{
    ImFontConfig cfg;
    cfg.FontDataOwnedByAtlas = false;

    static const ImWchar menu_ranges[] = { 0x002B, 0x002B, 0xE000, 0xF8FF, 0 };
    static const ImWchar esp_ranges[]  = { 0xE000, 0xF8FF, 0 };

    State& s = Get();
    if (menu_data && menu_size > 0)
        s.menu = ImGui::GetIO().Fonts->AddFontFromMemoryTTF((void*)menu_data, menu_size, menu_px, &cfg, menu_ranges);
    if (esp_data && esp_size > 0)
        s.esp = ImGui::GetIO().Fonts->AddFontFromMemoryTTF((void*)esp_data, esp_size, esp_px, &cfg, esp_ranges);
}

inline ImFont* FontFor(Font f) { return f == Font::Menu ? Get().menu : Get().esp; }

inline void Draw(ImDrawList* dl, ImVec2 pos, float px, const char* icon, ImU32 color, Font which = Font::Menu)
{
    ImFont* f = FontFor(which);
    if (!dl || !f || !icon) return;
    dl->AddText(f, px, pos, color, icon);
}

inline float Width(const char* icon, float px, Font which = Font::Menu)
{
    ImFont* f = FontFor(which);
    if (!f || !icon) return 0.f;
    return f->CalcTextSizeA(px, FLT_MAX, 0.f, icon).x;
}

} } // namespace Glass::Icons