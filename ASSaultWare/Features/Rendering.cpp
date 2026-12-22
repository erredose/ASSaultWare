#include "Rendering.hpp"

#include "../Systems/LogSystem/LogSystem.hpp"

#include "../ExternalLibraries/imgui/imgui.h"
#include "../ExternalLibraries/imgui/imgui_impl_opengl2.h"
#include "../ExternalLibraries/imgui/imgui_impl_win32.h"

#include "../Globals.hpp"
#include "../SDK/SDK.hpp"
#include "ESP.hpp"
#include "Menu.hpp"

ImFont* g_bigFont = nullptr;
ImFont* g_midFont = nullptr;
ImFont* g_stdFont = nullptr;


void CreateFonts()
{
        ImFontConfig bigFontCfg{};
        bigFontCfg.SizePixels = 40;

        ImFontConfig midFontCfg{};
        midFontCfg.SizePixels = 24;

        const auto io = ImGui::GetIO();
        g_stdFont = io.Fonts->AddFontDefault();
        g_midFont = io.Fonts->AddFontDefault(&midFontCfg);
        g_bigFont = io.Fonts->AddFontDefault(&bigFontCfg);
}

void Rendering::Init(HDC hdc) noexcept
{
        IMGUI_CHECKVERSION();

        ImGui::CreateContext();

        ImGuiIO& io = ImGui::GetIO();

        ImGui::StyleColorsDark();

        ImGuiStyle& style = ImGui::GetStyle();

        // Rounding
        style.WindowRounding = 8.0f;
        style.ChildRounding = 6.0f;
        style.FrameRounding = 5.0f;
        style.PopupRounding = 6.0f;
        style.ScrollbarRounding = 5.0f;
        style.GrabRounding = 5.0f;
        style.TabRounding = 5.0f;

        // Spacing
        style.WindowPadding = ImVec2(12, 12);
        style.FramePadding = ImVec2(40, 20);
        style.ItemSpacing = ImVec2(8, 8);
        style.ItemInnerSpacing = ImVec2(6, 6);

        // Borders
        style.WindowBorderSize = 0.0f;
        style.ChildBorderSize = 1.0f;
        style.FrameBorderSize = 0.0f;
        style.PopupBorderSize = 1.0f;

        ImVec4* c = style.Colors;

        // Orange accent
        constexpr ImVec4 orange = ImVec4(1.00f, 0.35f, 0.02f, 1.00f);
        constexpr ImVec4 orangeHover = ImVec4(1.00f, 0.45f, 0.05f, 1.00f);
        constexpr ImVec4 orangeActive = ImVec4(0.85f, 0.25f, 0.01f, 1.00f);

        // Black
        constexpr ImVec4 black = ImVec4(0.025f, 0.025f, 0.025f, 1.00f);
        constexpr ImVec4 grey = ImVec4(0.035f, 0.035f, 0.035f, 1.00f);
        constexpr ImVec4 lightGrey = ImVec4(0.050f, 0.050f, 0.050f, 1.00f);
        constexpr ImVec4 lightGrey2 = ImVec4(0.060f, 0.060f, 0.060f, 1.00f);

        // Main colors
        c[ImGuiCol_Text] = ImVec4(0.95f, 0.95f, 0.95f, 1.00f);
        c[ImGuiCol_TextDisabled] = ImVec4(0.45f, 0.45f, 0.45f, 1.00f);

        c[ImGuiCol_WindowBg] = black;
        c[ImGuiCol_ChildBg] = grey;
        c[ImGuiCol_PopupBg] = grey;

        // Borders
        c[ImGuiCol_Border] = orange;
        c[ImGuiCol_BorderShadow] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);

        // Frames
        c[ImGuiCol_FrameBg] = ImVec4(0.075f, 0.075f, 0.075f, 1.00f);
        c[ImGuiCol_FrameBgHovered] = ImVec4(0.075f, 0.075f, 0.075f, 1.00f);
        c[ImGuiCol_FrameBgActive] = ImVec4(0.075f, 0.075f, 0.075f, 1.00f);

        // Buttons
        c[ImGuiCol_Button] = lightGrey;
        c[ImGuiCol_ButtonHovered] = lightGrey2;
        c[ImGuiCol_ButtonActive] = lightGrey2;

        // Headers
        c[ImGuiCol_Header] = ImVec4(0.65f, 0.20f, 0.01f, 0.65f);
        c[ImGuiCol_HeaderHovered] = ImVec4(1.00f, 0.35f, 0.02f, 0.75f);
        c[ImGuiCol_HeaderActive] = orangeActive;

        // Checkboxes / sliders
        c[ImGuiCol_CheckMark] = orange;
        c[ImGuiCol_CheckboxSelectedBg] = lightGrey2;
        c[ImGuiCol_SliderGrab] = ImVec4(0.90f, 0.28f, 0.01f, 1.00f);
        c[ImGuiCol_SliderGrabActive] = orangeHover;

        // Scrollbar
        c[ImGuiCol_ScrollbarBg] = ImVec4(0.02f, 0.02f, 0.02f, 1.00f);
        c[ImGuiCol_ScrollbarGrab] = ImVec4(0.20f, 0.20f, 0.20f, 1.00f);
        c[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.35f, 0.18f, 0.02f, 1.00f);
        c[ImGuiCol_ScrollbarGrabActive] = orangeActive;

        // Separators
        c[ImGuiCol_Separator] = ImVec4(0.18f, 0.18f, 0.18f, 1.00f);
        c[ImGuiCol_SeparatorHovered] = orange;
        c[ImGuiCol_SeparatorActive] = orangeHover;

        // Title bar
        c[ImGuiCol_TitleBg] = black;
        c[ImGuiCol_TitleBgActive] = black;
        c[ImGuiCol_TitleBgCollapsed] = black;

        // Navigation highlight
        c[ImGuiCol_NavHighlight] = orange;

        ImGui_ImplWin32_Init(WindowFromDC(hdc));
        ImGui_ImplOpenGL2_Init();

        CreateFonts();
}

void Rendering::Render(HDC hdc) noexcept
{
        ImGui_ImplOpenGL2_NewFrame();
        ImGui_ImplWin32_NewFrame();

        ImGui::NewFrame();

        if (Globals::isMenuOpen)
                Menu::Draw();

        if (Globals::cfg.ESP)
                ESP::Draw();

        ImGui::Render();
        ImGui_ImplOpenGL2_RenderDrawData(ImGui::GetDrawData());
}

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
bool Rendering::DoWindowProcedure(
        HWND hWnd,
        UINT msg,
        WPARAM wParam,
        LPARAM lParam) noexcept
{
        ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam);

        if (Globals::isMenuOpen)
        {
                SDK::MouseLock::SetCursorState(true);
                return true;
        }

        SDK::MouseLock::SetCursorState(false);
        return false;
}
