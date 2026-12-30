// 0.1.5: o visual proprio da colecao, no lugar do theme.cpp do COGBox (que continua na pasta, fora do build:
// CMakeLists.txt). Mesma interface (theme.h) e o mesmo codigo de fontes e de estilo do COGBox (MIT); o que muda e o desenho:
//   - cores: vermelho do Raw, azul do SmackDown e dourado sobre um azul-marinho quase preto;
//   - formas: botoes e abas inclinados, como as placas dos logos SvR; paineis retos com a faixa vermelha, dourada e azul;
//   - botoes pequenos arredondados (th_button_pill) e teclas do controle (th_pad_key: L1 / R1, LB / RB);
//   - fundo (quando o jogo nao tem arte): uma arena escura com refletores, no lugar da cidade em ruinas.
#include "theme.h"
#include "util.h"
#include <vector>
#include "i18n.h"   // 0.2.0
#include <windows.h>
#include <string>
#include "imgui_internal.h"
#include "gen/font_title.h"
#include "gen/font_head.h"
#include "gen/font_body.h"
#include "gen/font_bodyb.h"

#include <cmath>
#include <cstdint>
#include <algorithm>

float g_ui = 1.0f;
float g_zoom = 1.0f;
ImFont *F_BODY, *F_BOLD, *F_SMALL, *F_HEAD, *F_TITLE, *F_HUGE;

static ImVec4 rgb(int r, int g, int b, float a = 1.0f) { return ImVec4(r / 255.0f, g / 255.0f, b / 255.0f, a); }
namespace col {   // 0.1.4: arena - navy, SmackDown blue edges, Raw red for the main action
const ImVec4 text    = rgb(236, 238, 244);
const ImVec4 dim     = rgb(178, 186, 204);
const ImVec4 faint   = rgb(120, 128, 148);
const ImVec4 red     = rgb(200, 20, 43);
const ImVec4 redHi   = rgb(227, 32, 58);
const ImVec4 redDark = rgb(120, 10, 24);
const ImVec4 amber   = rgb(240, 191, 76);
const ImVec4 good    = rgb(95, 208, 122);
const ImVec4 bad     = rgb(240, 80, 80);
const ImVec4 steel   = rgb(27, 32, 44);
const ImVec4 steelHi = rgb(42, 46, 56);
const ImVec4 edge    = rgb(120, 130, 154);
const ImVec4 panel   = rgb(8, 11, 19, 0.90f);
const ImVec4 shadow  = rgb(0, 0, 0, 0.55f);
}

static const ImVec4 kGold   = rgb(233, 185, 73);
static const ImVec4 kBlue   = rgb(38, 110, 214);    // SmackDown
static const ImVec4 kBlueHi = rgb(42, 107, 255);

ImU32 U(const ImVec4 &c, float alpha) { return ImGui::ColorConvertFloat4ToU32(ImVec4(c.x, c.y, c.z, c.w * alpha)); }

void theme_fonts(ImGuiIO &io)
{
    ImFontConfig fc;
    fc.FontDataOwnedByAtlas = false;
    fc.OversampleH = 2;
    static const ImWchar ranges[] = { 0x0020, 0x024F, 0x2000, 0x206F, 0x20AC, 0x20AC, 0x2122, 0x2122, 0x2190, 0x21FF, 0 };
    // 0.2.0: Windows' own fonts merged into each font for the translations COGBox's fonts don't cover - Cyrillic (Segoe
    // UI), Chinese (Microsoft YaHei), Japanese (Yu Gothic), Korean (Malgun Gothic). Loaded from the PC (nothing shipped);
    // glyphs are made only when used. Missing files (Wine without them) are skipped.
    std::string fontsDir;
    {
        wchar_t win[MAX_PATH] = L"";
        GetWindowsDirectoryW(win, MAX_PATH);
        char path[MAX_PATH * 3] = "";
        WideCharToMultiByte(CP_UTF8, 0, win, -1, path, sizeof path, nullptr, nullptr);
        fontsDir = std::string(path) + "\\Fonts\\";
    }
    // Each file is read once and shared by the six fonts (ImGui would otherwise keep a copy per font - the Chinese
    // one alone is ~20 MB); the buffers stay for the life of COGBox, as the atlas reads them when glyphs are made.
    static std::vector<std::vector<char>> files;
    if (files.empty())
        for (const char *f : { "segoeui.ttf", "msyh.ttc", "YuGothR.ttc", "malgun.ttf" }) {
            std::string data;
            if (read_file(fontsDir + f, data, 64u << 20) && !data.empty()) files.emplace_back(data.begin(), data.end());
        }
    auto merge = [&](float size) {
        for (std::vector<char> &data : files) {
            ImFontConfig mc;
            mc.MergeMode = true;
            mc.OversampleH = 1;
            mc.FontDataOwnedByAtlas = false;
            io.Fonts->AddFontFromMemoryTTF(data.data(), (int)data.size(), size, &mc);
        }
    };
    F_BODY  = io.Fonts->AddFontFromMemoryTTF((void *)font_body_data, sizeof font_body_data, T(18), &fc, ranges);
    merge(T(18));
    F_BOLD  = io.Fonts->AddFontFromMemoryTTF((void *)font_bodyb_data, sizeof font_bodyb_data, T(18), &fc, ranges);
    merge(T(18));
    F_SMALL = io.Fonts->AddFontFromMemoryTTF((void *)font_body_data, sizeof font_body_data, T(16.5f), &fc, ranges);
    merge(T(16.5f));
    F_HEAD  = io.Fonts->AddFontFromMemoryTTF((void *)font_head_data, sizeof font_head_data, T(22), &fc, ranges);
    merge(T(22));
    F_TITLE = io.Fonts->AddFontFromMemoryTTF((void *)font_title_data, sizeof font_title_data, T(34), &fc, ranges);
    merge(T(34));
    F_HUGE  = io.Fonts->AddFontFromMemoryTTF((void *)font_title_data, sizeof font_title_data, T(64), &fc, ranges);
    merge(T(64));
    io.FontDefault = F_BODY;
    ImGui::GetStyle().FontSizeBase = F_BODY->LegacySize;
}

void theme_style()
{
    ImGuiStyle &s = ImGui::GetStyle();
    s.WindowRounding = 0; s.FrameRounding = S(2); s.GrabRounding = S(2); s.PopupRounding = S(2); s.ScrollbarRounding = S(2);
    s.TabRounding = 0; s.ChildRounding = 0;
    s.WindowBorderSize = 0; s.FrameBorderSize = 1; s.PopupBorderSize = 1;
    s.FramePadding = ImVec2(S(8), S(5)); s.ItemSpacing = ImVec2(S(10), S(8)); s.WindowPadding = ImVec2(S(14), S(12));
    s.ScrollbarSize = S(12); s.GrabMinSize = S(14);
    ImVec4 *c = s.Colors;
    c[ImGuiCol_Text] = col::text;
    c[ImGuiCol_TextDisabled] = col::faint;
    c[ImGuiCol_WindowBg] = ImVec4(0, 0, 0, 0);
    c[ImGuiCol_ChildBg] = ImVec4(0, 0, 0, 0);
    c[ImGuiCol_PopupBg] = ImVec4(0.035f, 0.05f, 0.09f, 0.98f);
    c[ImGuiCol_Border] = ImVec4(col::edge.x, col::edge.y, col::edge.z, 0.45f);
    c[ImGuiCol_FrameBg] = ImVec4(0.082f, 0.102f, 0.145f, 0.92f);
    c[ImGuiCol_FrameBgHovered] = ImVec4(0.09f, 0.13f, 0.21f, 1.0f);
    c[ImGuiCol_FrameBgActive] = ImVec4(0.12f, 0.17f, 0.27f, 1.0f);
    c[ImGuiCol_CheckMark] = col::redHi;
    c[ImGuiCol_SliderGrab] = col::red;
    c[ImGuiCol_SliderGrabActive] = col::redHi;
    c[ImGuiCol_Button] = col::steel;
    c[ImGuiCol_ButtonHovered] = col::steelHi;
    c[ImGuiCol_ButtonActive] = col::redDark;
    c[ImGuiCol_Header] = ImVec4(col::red.x, col::red.y, col::red.z, 0.55f);
    c[ImGuiCol_HeaderHovered] = ImVec4(col::red.x, col::red.y, col::red.z, 0.75f);
    c[ImGuiCol_HeaderActive] = col::redHi;
    c[ImGuiCol_Separator] = ImVec4(col::edge.x, col::edge.y, col::edge.z, 0.35f);
    c[ImGuiCol_ScrollbarBg] = ImVec4(0, 0, 0, 0.2f);
    c[ImGuiCol_ScrollbarGrab] = col::steelHi;
    c[ImGuiCol_ScrollbarGrabHovered] = col::edge;
    c[ImGuiCol_ScrollbarGrabActive] = kBlueHi;
    c[ImGuiCol_NavCursor] = kGold;
    c[ImGuiCol_PlotHistogram] = col::red;
    c[ImGuiCol_TextSelectedBg] = ImVec4(col::red.x, col::red.y, col::red.z, 0.5f);
    c[ImGuiCol_ModalWindowDimBg] = ImVec4(0, 0, 0, 0.6f);
}

// ---- shapes (0.1.4: "arena") ----------------------------------------------------------------------------------------

// A panel: a plain box (the cut of COGBox's plates is not drawn; c is kept for the interface).
static void cut_path(ImDrawList *dl, ImVec2 a, ImVec2 b, float)
{
    dl->PathLineTo(a);
    dl->PathLineTo(ImVec2(b.x, a.y));
    dl->PathLineTo(b);
    dl->PathLineTo(ImVec2(a.x, b.y));
}

// A slanted plate (parallelogram) in the box a-b: the top leans right by k.
static void slant_path(ImDrawList *dl, ImVec2 a, ImVec2 b, float k)
{
    dl->PathLineTo(ImVec2(a.x + k, a.y));
    dl->PathLineTo(ImVec2(b.x, a.y));
    dl->PathLineTo(ImVec2(b.x - k, b.y));
    dl->PathLineTo(ImVec2(a.x, b.y));
}

// The red, gold and blue line along the top of a panel (and of the window).
void th_tape(ImDrawList *dl, ImVec2 a, float x1, float h, float al)
{
    const float mid = (a.x + x1) * 0.5f;
    dl->AddRectFilledMultiColor(a, ImVec2(mid, a.y + h), U(col::redHi, al), U(kGold, al), U(kGold, al), U(col::redHi, al));
    dl->AddRectFilledMultiColor(ImVec2(mid, a.y), ImVec2(x1, a.y + h), U(kGold, al), U(kBlueHi, al), U(kBlueHi, al), U(kGold, al));
}

// A controller key (L1 / R1, LB / RB): a light key cap centred on c; draw = false only measures. Returns its width.
float th_pad_key(ImDrawList *dl, ImVec2 c, float h, const char *label, bool draw)
{
    const float fs = h * 0.60f;
    const ImVec2 ts = F_BOLD->CalcTextSizeA(fs, FLT_MAX, 0, label);
    const float w = std::max(h * 1.38f, ts.x + h * 0.6f);
    if (!draw) return w;
    const ImVec2 a(c.x - w * 0.5f, c.y - h * 0.5f), b(c.x + w * 0.5f, c.y + h * 0.5f);
    dl->AddRectFilled(ImVec2(a.x, a.y + h * 0.08f), ImVec2(b.x, b.y + h * 0.08f), IM_COL32(138, 146, 166, 255), h * 0.26f);
    dl->AddRectFilled(a, b, IM_COL32(232, 235, 242, 255), h * 0.26f);
    dl->AddText(F_BOLD, fs, ImVec2(c.x - ts.x * 0.5f, c.y - ts.y * 0.5f), IM_COL32(17, 21, 31, 255), label);
    return w;
}

void th_plate_fill(ImDrawList *dl, ImVec2 a, ImVec2 b, float c, ImU32 fill)
{
    cut_path(dl, a, b, c);
    dl->PathFillConvex(fill);
}

void th_rivet(ImDrawList *dl, ImVec2 c, float r, float al)   // (a small round stud, kept for callers; panels have none)
{
    dl->AddCircleFilled(c, r, U(col::steelHi, al), 12);
    dl->AddCircle(c, r, U(col::edge, 0.6f * al), 12, S(1));
}

void th_plate(ImDrawList *dl, ImVec2 a, ImVec2 b, float c, bool lit, float al)
{
    // shadow, a dark navy body, a thin edge and the red-gold-blue line at the top
    if (al > 0.9f) th_plate_fill(dl, ImVec2(a.x + S(4), a.y + S(5)), ImVec2(b.x + S(4), b.y + S(5)), c, U(col::shadow, al));
    th_plate_fill(dl, a, b, c, U(lit ? rgb(27, 32, 44) : rgb(10, 14, 23), al));
    dl->AddRect(a, b, U(col::text, (lit ? 0.45f : 0.14f)), 0, 0, S(1));
    th_tape(dl, a, b.x, S(4), 1.0f);
}

void th_hazard(ImDrawList *dl, ImVec2 a, ImVec2 b, float al)   // ring ropes: blue, white and red slanted stripes
{
    dl->PushClipRect(a, b, true);
    dl->AddRectFilled(a, b, U(col::steel, al));
    float h = b.y - a.y, w = h * 0.9f;
    int i = 0;
    for (float x = a.x - h; x < b.x + h; x += 2 * w, ++i)
        dl->AddQuadFilled(ImVec2(x, b.y), ImVec2(x + w, b.y), ImVec2(x + w + h, a.y), ImVec2(x + h, a.y),
                          U(i % 3 == 0 ? kBlue : i % 3 == 1 ? col::text : col::red, al * 0.85f));
    dl->PopClipRect();
}

void th_cog(ImDrawList *dl, ImVec2 c, float r, int teeth, float ang, ImU32 colr, ImU32 hole)   // (COGBox's, unchanged)
{
    float inner = r * 0.78f, toothW = 3.14159265f / teeth * 0.95f;
    for (int i = 0; i < teeth; i++) {
        float t = ang + i * 2 * 3.14159265f / teeth;
        float t0 = t - toothW * 0.5f, t1 = t + toothW * 0.5f;
        ImVec2 p0(c.x + cosf(t0) * inner * 0.98f, c.y + sinf(t0) * inner * 0.98f);
        ImVec2 p1(c.x + cosf(t1) * inner * 0.98f, c.y + sinf(t1) * inner * 0.98f);
        ImVec2 p2(c.x + cosf(t1 - toothW * 0.12f) * r, c.y + sinf(t1 - toothW * 0.12f) * r);
        ImVec2 p3(c.x + cosf(t0 + toothW * 0.12f) * r, c.y + sinf(t0 + toothW * 0.12f) * r);
        dl->AddQuadFilled(p0, p1, p2, p3, colr);
    }
    dl->AddCircleFilled(c, inner, colr, 48);
    dl->AddCircleFilled(c, r * 0.32f, hole, 32);
    for (int i = 0; i < 4; i++) {
        float t = ang + 0.785f + i * 1.5708f;
        dl->AddCircleFilled(ImVec2(c.x + cosf(t) * r * 0.55f, c.y + sinf(t) * r * 0.55f), r * 0.11f, hole, 16);
    }
}

void th_heading(const char *text, float x1)
{
    text = tr(text);   // 0.2.0
    ImDrawList *dl = ImGui::GetWindowDrawList();
    ImGui::PushFont(F_HEAD, FS(F_HEAD));
    ImVec2 p = ImGui::GetCursorScreenPos();
    float h = ImGui::GetTextLineHeight();
    // two slanted bars, red then blue
    const float y0 = p.y + h * 0.16f, y1 = p.y + h * 0.88f, k = (y1 - y0) * 0.35f;
    slant_path(dl, ImVec2(p.x, y0), ImVec2(p.x + S(6) + k, y1), k);
    dl->PathFillConvex(U(col::redHi));
    slant_path(dl, ImVec2(p.x + S(7), y0), ImVec2(p.x + S(13) + k, y1), k);
    dl->PathFillConvex(U(kBlueHi));
    ImGui::SetCursorScreenPos(ImVec2(p.x + S(20) + k, p.y));
    ImGui::TextUnformatted(text);
    float tx = p.x + S(20) + k + ImGui::CalcTextSize(text).x + S(12);
    if (x1 > tx)
        dl->AddRectFilledMultiColor(ImVec2(tx, p.y + h * 0.55f), ImVec2(x1, p.y + h * 0.55f + S(1)), U(col::edge, 0.55f), U(col::edge, 0.0f),
                                    U(col::edge, 0.0f), U(col::edge, 0.55f));
    ImGui::PopFont();
}

static bool slant_button(const char *label, ImVec2 size, bool enabled, ImFont *font, bool red, bool selected)
{
    label = tr(label);   // 0.2.0
    ImGui::PushID(label);
    if (!enabled) ImGui::BeginDisabled();
    ImVec2 a = ImGui::GetCursorScreenPos();
    ImGui::PushStyleColor(ImGuiCol_NavCursor, ImVec4(0, 0, 0, 0));   // (COGBox 0.5.0) our own focus outline only
    bool clicked = ImGui::InvisibleButton("##b", size, ImGuiButtonFlags_EnableNav);
    ImGui::PopStyleColor();
    bool hov = ImGui::IsItemHovered(), held = ImGui::IsItemActive(), focused = (ImGui::IsItemFocused() && GImGui->NavCursorVisible) || selected;
    if (!enabled) ImGui::EndDisabled();
    ImVec2 b(a.x + size.x, a.y + size.y);
    ImDrawList *dl = ImGui::GetWindowDrawList();
    const float k = std::min(size.y * 0.25f, S(16)), al = enabled ? 1.0f : 0.45f;
    slant_path(dl, ImVec2(a.x + S(2), a.y + S(3)), ImVec2(b.x + S(2), b.y + S(3)), k);
    dl->PathFillConvex(U(col::shadow, al));
    ImVec4 top, bot;
    if (red) { top = held ? col::redDark : (hov || focused) ? col::redHi : col::red; bot = ImVec4(top.x * 0.74f, top.y * 0.5f, top.z * 0.62f, 1); }
    else { top = held ? col::steel : (hov || focused) ? rgb(62, 68, 82) : col::steelHi; bot = ImVec4(top.x * 0.86f, top.y * 0.86f, top.z * 0.86f, 1); }
    int v0 = dl->VtxBuffer.Size;
    slant_path(dl, a, b, k);
    dl->PathFillConvex(IM_COL32_WHITE);
    ImGui::ShadeVertsLinearColorGradientKeepAlpha(dl, v0, dl->VtxBuffer.Size, a, ImVec2(a.x, b.y), U(top, al), U(bot, al));
    slant_path(dl, a, b, k);
    const ImVec4 line = focused ? col::text : red ? rgb(255, 120, 120) : col::edge;
    dl->PathStroke(U(line, (focused ? 0.95f : hov ? 0.85f : 0.55f) * al), ImDrawFlags_Closed, S(focused ? 2.0f : 1.0f));
    ImFont *f = font ? font : F_BOLD;
    ImGui::PushFont(f, FS(f));
    const char *end = ImGui::FindRenderedTextEnd(label);
    ImVec2 ts = ImGui::CalcTextSize(label, end);
    ImVec2 tp(a.x + (size.x - ts.x) * 0.5f, a.y + (size.y - ts.y) * 0.5f + (held ? S(1) : 0));
    dl->AddText(ImVec2(tp.x + S(1), tp.y + S(1)), U(col::shadow, al), label, end);
    dl->AddText(tp, U(col::text, al), label, end);
    ImGui::PopFont();
    ImGui::PopID();
    return clicked && enabled;
}

bool th_button_red(const char *label, ImVec2 size, bool enabled, ImFont *font, bool selected) { return slant_button(label, size, enabled, font, true, selected); }
bool th_button(const char *label, ImVec2 size, bool enabled, ImFont *font, bool selected) { return slant_button(label, size, enabled, font, false, selected); }

// The small round buttons of the library's top row; red = an update.
bool th_button_pill(const char *label, ImVec2 size, bool enabled, ImFont *font, bool selected, bool red)
{
    label = tr(label);
    ImGui::PushID(label);
    if (!enabled) ImGui::BeginDisabled();
    const ImVec2 a = ImGui::GetCursorScreenPos(), b(a.x + size.x, a.y + size.y);
    ImGui::PushStyleColor(ImGuiCol_NavCursor, ImVec4(0, 0, 0, 0));
    const bool clicked = ImGui::InvisibleButton("##b", size, ImGuiButtonFlags_EnableNav);
    ImGui::PopStyleColor();
    const bool hov = ImGui::IsItemHovered(), held = ImGui::IsItemActive(), focused = (ImGui::IsItemFocused() && GImGui->NavCursorVisible) || selected;
    if (!enabled) ImGui::EndDisabled();
    ImDrawList *dl = ImGui::GetWindowDrawList();
    const float al = enabled ? 1.0f : 0.5f, r = size.y * 0.5f;
    const ImVec4 body = red ? (held ? col::redDark : hov || focused ? col::redHi : col::red)
                            : held ? rgb(20, 24, 34) : hov || focused ? rgb(48, 55, 72, 0.95f) : rgb(12, 16, 25, 0.80f);
    dl->AddRectFilled(a, b, U(body, al), r);
    dl->AddRect(a, b, U(col::text, (focused ? 0.95f : hov ? 0.5f : 0.2f) * al), r, 0, S(focused ? 2.0f : 1.0f));
    ImFont *f = font ? font : F_BOLD;
    const char *end = ImGui::FindRenderedTextEnd(label);
    const ImVec2 ts = f->CalcTextSizeA(FS(f), FLT_MAX, 0, label, end);
    dl->AddText(f, FS(f), ImVec2(a.x + (size.x - ts.x) * 0.5f, a.y + (size.y - ts.y) * 0.5f), U(col::text, al), label, end);
    ImGui::PopID();
    return clicked && enabled;
}

bool th_tab(const char *label, bool selected, ImVec2 size)
{
    label = tr(label);   // 0.2.0
    ImGui::PushID(label);
    ImVec2 a = ImGui::GetCursorScreenPos();
    bool clicked = ImGui::InvisibleButton("##t", size);
    bool hov = ImGui::IsItemHovered(), focused = ImGui::IsItemFocused() && GImGui->NavCursorVisible;
    ImVec2 b(a.x + size.x, a.y + size.y);
    ImDrawList *dl = ImGui::GetWindowDrawList();
    const float k = S(11);
    slant_path(dl, a, b, k);
    dl->PathFillConvex(U(selected ? col::red : hov ? rgb(48, 55, 72) : rgb(27, 32, 44, 0.94f)));
    if (focused) { slant_path(dl, a, b, k); dl->PathStroke(U(col::text, 0.8f), ImDrawFlags_Closed, S(1.5f)); }
    float fs = FS(F_HEAD) * 0.86f;
    ImGui::PushFont(F_HEAD, fs);
    ImVec2 ts = ImGui::CalcTextSize(label);
    if (ts.x > size.x - S(8) - k && ts.x > 0) {   // (COGBox GitHub #425) a long name is made smaller to fit
        ImGui::PopFont();
        fs *= std::max(0.6f, (size.x - S(8) - k) / ts.x);
        ImGui::PushFont(F_HEAD, fs);
        ts = ImGui::CalcTextSize(label);
    }
    dl->AddText(ImVec2(a.x + (size.x - ts.x) * 0.5f, a.y + (size.y - ts.y) * 0.5f + S(1)), U(selected ? col::text : col::dim), label);
    ImGui::PopFont();
    ImGui::PopID();
    return clicked;
}

void th_lamp(ImDrawList *dl, ImVec2 c, float r, int state)   // (COGBox's lamp; "off" in the navy palette)
{
    ImVec4 k = state == 1 ? col::good : state == 2 ? col::amber : state == 3 ? col::bad : col::faint;
    if (state) dl->AddCircleFilled(c, r * 2.0f, U(k, 0.18f), 16);
    dl->AddCircleFilled(c, r, U(k), 16);
    dl->AddCircleFilled(ImVec2(c.x - r * 0.3f, c.y - r * 0.3f), r * 0.35f, IM_COL32(255, 255, 255, 90), 8);
    dl->AddCircle(c, r, U(col::shadow), 16, S(1));
}

// ---- the background: an arena (0.1.4) --------------------------------------------------------------------------------
static float hash1(float x) { float s = sinf(x * 127.1f) * 43758.5453f; return s - floorf(s); }

void th_background(ImDrawList *dl, ImVec2 size, double t, ImVec4 tint)
{
    // dark navy at the top to the game's colour, dimmed, at the floor
    ImVec4 top(0.012f, 0.016f, 0.035f, 1), floor_(0.03f + tint.x * 0.14f, 0.035f + tint.y * 0.14f, 0.06f + tint.z * 0.14f, 1);
    dl->AddRectFilledMultiColor(ImVec2(0, 0), size, U(top), U(top), U(floor_), U(floor_));
    // the crowd: dim rows of heads below the middle, a camera flash now and then
    for (int row = 0; row < 5; ++row) {
        const float y = size.y * (0.58f + row * 0.07f), r = S(5 + row * 1.5f);
        int n = 0;
        for (float x = -r + fmodf(row * 17.0f, r * 2); x < size.x + r; x += r * (1.3f + hash1(row * 31.0f + n) * 0.9f), ++n) {
            const float h = hash1(row * 13.0f + n * 0.71f);   // heads of different sizes and heights, overlapping
            dl->AddCircleFilled(ImVec2(x, y + h * r * 1.3f), r * (0.8f + 0.45f * h), U(ImVec4(0.0f, 0.0f, 0.02f, 1), 0.20f + row * 0.07f), 10);
        }
        dl->AddRectFilled(ImVec2(0, y + r * 1.2f), ImVec2(size.x, y + size.y * 0.07f + r), U(ImVec4(0.0f, 0.0f, 0.02f, 1), 0.20f + row * 0.07f));
    }
    for (int i = 0; i < 26; ++i) {
        const float period = 2.5f + hash1(i * 4.1f) * 4.0f, phase = fmodf((float)t + hash1(i * 7.3f) * period, period);
        if (phase > 0.12f) continue;
        const ImVec2 p(hash1(i * 1.9f) * size.x, size.y * (0.56f + hash1(i * 2.7f) * 0.34f));
        const float al = 1.0f - phase / 0.12f;
        dl->AddCircleFilled(p, S(10), U(ImVec4(1, 1, 1, 1), 0.10f * al), 12);
        dl->AddCircleFilled(p, S(2.2f), U(ImVec4(1, 1, 1, 1), 0.85f * al), 8);
    }
    // four spotlights from the rig above, swinging slowly; the outer two blue and red
    const ImVec4 beams[4] = { kBlue, ImVec4(0.9f, 0.9f, 1, 1), ImVec4(0.9f, 0.9f, 1, 1), col::red };
    for (int i = 0; i < 4; ++i) {
        const float x0 = size.x * (0.12f + i * 0.25f), sw = sinf((float)t * 0.25f + i * 1.7f) * size.x * 0.06f;
        const float x1 = x0 + sw + (i < 2 ? 1 : -1) * size.x * 0.05f, w = size.x * 0.09f;
        dl->AddTriangleFilled(ImVec2(x0, 0), ImVec2(x1 - w, size.y * 0.75f), ImVec2(x1 + w, size.y * 0.75f), U(beams[i], 0.045f));
        dl->AddTriangleFilled(ImVec2(x0, 0), ImVec2(x1 - w * 0.45f, size.y * 0.75f), ImVec2(x1 + w * 0.45f, size.y * 0.75f), U(beams[i], 0.04f));
        dl->AddCircleFilled(ImVec2(x0, S(4)), S(6), U(ImVec4(1, 1, 1, 1), 0.5f), 12);
    }
    // the side glows: SmackDown blue on the left, Raw red on the right
    const float gw = size.x * 0.35f;
    dl->AddRectFilledMultiColor(ImVec2(0, 0), ImVec2(gw, size.y), U(kBlue, 0.16f), U(kBlue, 0.0f), U(kBlue, 0.0f), U(kBlue, 0.16f));
    dl->AddRectFilledMultiColor(ImVec2(size.x - gw, 0), size, U(col::red, 0.0f), U(col::red, 0.16f), U(col::red, 0.16f), U(col::red, 0.0f));
    // vignette
    float v = std::min(size.x, size.y) * 0.22f;
    dl->AddRectFilledMultiColor(ImVec2(0, size.y - v), size, IM_COL32(0, 0, 0, 0), IM_COL32(0, 0, 0, 0), IM_COL32(0, 0, 0, 160), IM_COL32(0, 0, 0, 160));
}
