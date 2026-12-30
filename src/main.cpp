#include "imgui.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

struct Hero {
    std::string name;
    float x, y;
    float hp;
    bool visible; // Demonstration data only; never read from Dota 2.
};

static void draw_demo_map(const std::vector<Hero>& heroes, bool show_heroes) {
    ImGui::TextDisabled("Demo minimap (synthetic data; not connected to Dota 2)");
    ImVec2 p = ImGui::GetCursorScreenPos();
    ImVec2 size(300, 220);
    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->AddRectFilled(p, ImVec2(p.x + size.x, p.y + size.y), IM_COL32(27, 42, 39, 255), 8);
    dl->AddRect(p, ImVec2(p.x + size.x, p.y + size.y), IM_COL32(80, 110, 95, 255), 8);
    dl->AddLine(ImVec2(p.x + 15, p.y + 200), ImVec2(p.x + 280, p.y + 15), IM_COL32(75, 90, 75, 255), 5);
    dl->AddLine(ImVec2(p.x + 15, p.y + 15), ImVec2(p.x + 280, p.y + 200), IM_COL32(75, 90, 75, 255), 5);
    if (show_heroes) {
        for (const auto& h : heroes) {
            ImVec2 c(p.x + h.x * size.x, p.y + h.y * size.y);
            dl->AddCircleFilled(c, 6, h.visible ? IM_COL32(80, 220, 130, 255) : IM_COL32(230, 90, 90, 255));
        }
    }
    ImGui::Dummy(size);
}

int main() {
    if (!glfwInit()) return 1;
    const char* glsl = "#version 130";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
    GLFWwindow* window = glfwCreateWindow(1100, 760, "Dota 2 Training Overlay - Offline Demo", nullptr, nullptr);
    if (!window) { glfwTerminate(); return 1; }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl);

    bool esp = true, dodge = true, map = true, last_hit = true;
    bool show_unknown = false;
    float projectile_speed = 900.0f;
    float creep_distance = 420.0f;
    float attack_damage = 68.0f;
    float creep_hp = 310.0f;
    float attack_point = 0.30f;
    const std::vector<Hero> heroes = {
        {"Radiant Scout", 0.20f, 0.75f, 0.82f, true},
        {"Dire Scout", 0.76f, 0.22f, 0.56f, false},
        {"Mid Lane", 0.49f, 0.48f, 1.00f, true}
    };

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::SetNextWindowSize(ImVec2(720, 650), ImGuiCond_FirstUseEver);
        ImGui::Begin("Dota 2 Training Overlay | Offline Demo");
        ImGui::TextColored(ImVec4(0.35f, 0.85f, 0.55f, 1.0f), "Standalone training utility");
        ImGui::SameLine();
        ImGui::TextDisabled("| no game connection / no injection");
        ImGui::Separator();

        if (ImGui::BeginTabBar("tabs")) {
            if (ImGui::BeginTabItem("Features")) {
                ImGui::Checkbox("ESP-style practice markers", &esp);
                ImGui::SameLine(); ImGui::Checkbox("Dodge trainer", &dodge);
                ImGui::Checkbox("Map awareness demo", &map);
                ImGui::SameLine(); ImGui::Checkbox("Last-hit calculator", &last_hit);
                ImGui::Checkbox("Show unknown demo marker", &show_unknown);
                ImGui::TextWrapped("Markers and alerts below use generated sample values only. This app does not inspect, overlay, or control the game.");
                if (esp) {
                    ImGui::SeparatorText("Practice markers");
                    for (const auto& h : heroes) {
                        ImGui::BulletText("%s | HP: %.0f%% | %s", h.name.c_str(), h.hp * 100.0f,
                                          h.visible ? "visible in demo" : "not currently visible in demo");
                    }
                    if (show_unknown) ImGui::BulletText("Unknown marker | sample only");
                }
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Dodge trainer")) {
                ImGui::TextWrapped("A timing exercise, not an in-game auto-dodge. Adjust the sample projectile and reaction window.");
                static float reaction_ms = 250.0f;
                ImGui::SliderFloat("Reaction time (ms)", &reaction_ms, 80.0f, 700.0f);
                ImGui::SliderFloat("Projectile speed (units/s)", &projectile_speed, 200.0f, 1800.0f);
                static float distance = 650.0f;
                ImGui::SliderFloat("Sample distance (units)", &distance, 100.0f, 1200.0f);
                float impact_ms = distance / std::max(projectile_speed, 1.0f) * 1000.0f;
                ImGui::Text("Estimated time to impact: %.0f ms", impact_ms);
                ImGui::TextColored(impact_ms > reaction_ms ? ImVec4(0.3f,0.9f,0.4f,1) : ImVec4(1,0.55f,0.25f,1),
                    "%s", impact_ms > reaction_ms ? "Practice window: reaction may be possible" : "Practice window: reaction is late");
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Map awareness")) {
                if (map) draw_demo_map(heroes, esp);
                else ImGui::TextDisabled("Map awareness demo is disabled.");
                ImGui::TextWrapped("This is a fictional minimap. It does not reveal fog-of-war or hidden enemy positions.");
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Last-hit calculator")) {
                ImGui::TextWrapped("Estimate a practice attack timing from values you enter manually.");
                ImGui::SliderFloat("Your attack damage", &attack_damage, 20.0f, 180.0f);
                ImGui::SliderFloat("Creep HP", &creep_hp, 1.0f, 900.0f);
                ImGui::SliderFloat("Distance to creep", &creep_distance, 50.0f, 900.0f);
                ImGui::SliderFloat("Attack point (seconds)", &attack_point, 0.1f, 0.8f);
                float travel = creep_distance / std::max(projectile_speed, 1.0f);
                float hits = std::ceil(creep_hp / std::max(attack_damage, 1.0f));
                ImGui::Text("Estimated attacks to kill: %.0f", hits);
                ImGui::Text("Your attack point + projectile travel: %.2f s", attack_point + travel);
                ImGui::TextDisabled("Manual estimate only; armor, regen, allied damage and animation rules are not modeled.");
                ImGui::EndTabItem();
            }
            ImGui::EndTabBar();
        }
        ImGui::Separator();
        ImGui::TextDisabled("Safety boundary: no process access, memory reading, packet inspection, input automation, or game-file modification.");
        ImGui::End();

        ImGui::Render();
        int w, h; glfwGetFramebufferSize(window, &w, &h);
        glViewport(0, 0, w, h);
        glClearColor(0.07f, 0.08f, 0.10f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
