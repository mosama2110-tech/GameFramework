#include <raylib.h>

#include <rlImGui.h>
#include <imgui.h>

#include <gameMain.h>
int main()
{
#if PRODUCTION_BUILD == 1
    SetTraceLogLevel(LOG_NONE);
#endif

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);

    InitWindow(800, 450, "My First Game");
    SetExitKey(KEY_NULL);
    SetTargetFPS(240);

#pragma region imguiSetup
    rlImGuiSetup(true);

    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.FontGlobalScale = 2;
#pragma endregion

    if(!initGame()) return 1;
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(BLACK);

        rlImGuiBegin();

        //docking stuff
        ImGui::PushStyleColor(ImGuiCol_WindowBg, {});
        ImGui::PushStyleColor(ImGuiCol_DockingEmptyBg, {});
        ImGui::DockSpaceOverViewport(ImGui::GetMainViewport());
        ImGui::PopStyleColor(2);

        if(!updateGame()) CloseWindow();

        rlImGuiEnd();
        EndDrawing();
    }

    CloseWindow();
    closeGame();
    rlImGuiShutdown();

    

    return 0;
}