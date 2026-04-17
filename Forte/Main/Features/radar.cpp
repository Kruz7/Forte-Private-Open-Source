#include "radar.hpp"
#include <Main/Cheat.hpp>
#include <Utils/Render/Interface.hpp>
#include <cmath>
#include <string>
#include <algorithm>

extern M_base::Interface interfaceObject;
#define M_PI 3.14159265358979323846

namespace Cheat {
namespace Radar {
    static Vector3D cachedCameraPos = Vector3D(0, 0, 0);
    static Vector3D cachedPlayerPos = Vector3D(0, 0, 0);
    static float cachedHeading = 0.0f;
    static float targetHeading = 0.0f;
    static float animationTime = 0.0f;
    static int frameSkip = 0;
    static const int FRAME_SKIP_COUNT = 2;

    float GetPlayerHeading() {
        if (frameSkip <= 0) {
            frameSkip = FRAME_SKIP_COUNT;
            CCamGameplayDirector* pCamGameplayDirector = (CCamGameplayDirector*)M_base::mem::Read<uint64_t>(C_Five.Camera);
            if (!pCamGameplayDirector) return cachedHeading;
            CCamFollowPedCamera* FollowPedCamera = pCamGameplayDirector->GetFollowPedCamera();
            if (!FollowPedCamera) return cachedHeading;
            cachedCameraPos = FollowPedCamera->GetCameraPosition();
            cachedPlayerPos = C_Five.GetLocalPlayerInfo().WorldPos;
            float dx = cachedCameraPos.x - cachedPlayerPos.x;
            float dy = cachedCameraPos.y - cachedPlayerPos.y;
            float headingRadians = atan2(dy, dx);
            float headingDegrees = headingRadians * (180.0f / static_cast<float>(M_PI));
            headingDegrees -= 90.0f;
            while (headingDegrees < 0.0f) headingDegrees += 360.0f;
            while (headingDegrees > 360.0f) headingDegrees -= 360.0f;
            targetHeading = headingDegrees;
        } else {
            frameSkip--;
        }
        float diff = targetHeading - cachedHeading;
        if (diff > 180.0f) diff -= 360.0f;
        if (diff < -180.0f) diff += 360.0f;
        cachedHeading += diff * 0.2f;
        while (cachedHeading < 0.0f) cachedHeading += 360.0f;
        while (cachedHeading > 360.0f) cachedHeading -= 360.0f;
        return cachedHeading;
    }

    bool HandleRadarDragging(ImVec2 radarPos, int radarSize, bool isMenuOpen) {
        if (!isMenuOpen) return false;
        ImGuiIO& io = ImGui::GetIO();
        ImVec2 mousePos = io.MousePos;
        bool mouseOverRadar = (mousePos.x >= radarPos.x && mousePos.x <= radarPos.x + radarSize &&
                               mousePos.y >= radarPos.y && mousePos.y <= radarPos.y + radarSize);
        if (mouseOverRadar && io.MouseDown[0] && !Config.Radar.isDragging) {
            Config.Radar.isDragging = true;
            Config.Radar.useCustomPos = true;
        }
        if (!io.MouseDown[0] && Config.Radar.isDragging) {
            Config.Radar.isDragging = false;
        }
        if (Config.Radar.isDragging) {
            Config.Radar.customPosX += io.MouseDelta.x;
            Config.Radar.customPosY += io.MouseDelta.y;
            int screenWidth = GetSystemMetrics(SM_CXSCREEN);
            int screenHeight = GetSystemMetrics(SM_CYSCREEN);
            Config.Radar.customPosX = (std::max)(0.0f, (std::min)(Config.Radar.customPosX, (float)(screenWidth - radarSize)));
            Config.Radar.customPosY = (std::max)(0.0f, (std::min)(Config.Radar.customPosY, (float)(screenHeight - radarSize)));
            return true;
        }
        return false;
    }

    void CalcRadarPoint(Vector3D worldPos, float* screenX, float* screenY, float radarRange, float radarSize, ImVec2 radarCenter, float playerYaw) {
        float fy = playerYaw * static_cast<float>(M_PI) / 180.0f;
        float fc = cos(fy);
        float fs = sin(fy);
        auto localplayer = C_Five.GetLocalPlayerInfo();
        Vector3D myPos = localplayer.WorldPos;
        float dx = worldPos.x - myPos.x;
        float dy = worldPos.y - myPos.y;
        float px = -(dy * (-fc) + (dx * fs));
        float py = -(dx * (-fc) - (dy * fs));
        float scaledX = radarCenter.x + (px / radarRange) * (radarSize / 2);
        float scaledY = radarCenter.y + (py / radarRange) * (radarSize / 2);
        if (Config.Radar.circleStyle) {
            float dx = scaledX - radarCenter.x;
            float dy = scaledY - radarCenter.y;
            float distance = sqrt(dx * dx + dy * dy);
            float maxDistance = radarSize / 2;
            if (distance > maxDistance) {
                float scale = maxDistance / distance;
                scaledX = radarCenter.x + dx * scale;
                scaledY = radarCenter.y + dy * scale;
            }
        } else {
            float halfSize = radarSize / 2;
            if (scaledX < radarCenter.x - halfSize) scaledX = radarCenter.x - halfSize;
            if (scaledY < radarCenter.y - halfSize) scaledY = radarCenter.y - halfSize;
            if (scaledX > radarCenter.x + halfSize) scaledX = radarCenter.x + halfSize;
            if (scaledY > radarCenter.y + halfSize) scaledY = radarCenter.y + halfSize;
        }
        *screenX = scaledX;
        *screenY = scaledY;
    }

    void DrawPlayerDirection(ImDrawList* drawList, ImVec2 radarCenter, float playerYaw, ImColor color) {
        float rad_dir = (-playerYaw) * static_cast<float>(M_PI) / 180.0f;
        ImVec2 points[3] = { ImVec2(0.0f, -10.0f), ImVec2(-5.0f, 5.0f), ImVec2(5.0f, 5.0f) };
        ImVec2 rotatedPoints[3];
        for (int i = 0; i < 3; i++) {
            rotatedPoints[i].x = (points[i].x * cos(rad_dir) - points[i].y * sin(rad_dir)) + radarCenter.x;
            rotatedPoints[i].y = (points[i].y * cos(rad_dir) + points[i].x * sin(rad_dir)) + radarCenter.y;
        }
        drawList->AddTriangleFilled(rotatedPoints[0], rotatedPoints[1], rotatedPoints[2], color);
    }

    void DrawRadar(ImDrawList* drawList) {
        static float lastFrameTime = static_cast<float>(ImGui::GetTime());
        float currentTime = static_cast<float>(ImGui::GetTime());
        float deltaTime = currentTime - lastFrameTime;
        lastFrameTime = currentTime;
        animationTime += deltaTime * 0.5f;
        if (animationTime > 1.0f) animationTime -= 1.0f;
        if (!Config.Radar.enable) return;
        int screenWidth = GetSystemMetrics(SM_CXSCREEN);
        int screenHeight = GetSystemMetrics(SM_CYSCREEN);
        int radarSize = Config.Radar.size;
        ImVec2 radarPos;
        if (Config.Radar.useCustomPos) {
            radarPos = ImVec2(static_cast<float>(Config.Radar.customPosX), static_cast<float>(Config.Radar.customPosY));
        } else {
            switch (Config.Radar.position) {
                case 0: radarPos = ImVec2(20.0f, 20.0f); break;
                case 1: radarPos = ImVec2(static_cast<float>(screenWidth - radarSize - 20), 20.0f); break;
                case 2: radarPos = ImVec2(20.0f, static_cast<float>(screenHeight - radarSize - 20)); break;
                case 3: radarPos = ImVec2(static_cast<float>(screenWidth - radarSize - 20), static_cast<float>(screenHeight - radarSize - 20)); break;
                default: radarPos = ImVec2(20.0f, 20.0f);
            }
        }
        bool isMenuOpen = interfaceObject.GetMenuOpen();
        bool isDragging = HandleRadarDragging(radarPos, radarSize, isMenuOpen);
        if (isDragging) {
            radarPos = ImVec2(Config.Radar.customPosX, Config.Radar.customPosY);
        }
        ImVec2 radarCenter = ImVec2(radarPos.x + radarSize / 2, radarPos.y + radarSize / 2);
        ImColor backgroundColor = ImColor(
            Config.Radar.backgroundColor[0],
            Config.Radar.backgroundColor[1],
            Config.Radar.backgroundColor[2],
            Config.Radar.backgroundColor[3]);
        ImColor borderColor = ImColor(
            Config.Radar.borderColor[0],
            Config.Radar.borderColor[1],
            Config.Radar.borderColor[2],
            Config.Radar.borderColor[3]);
        ImColor gridColor = ImColor(
            borderColor.Value.x,
            borderColor.Value.y,
            borderColor.Value.z,
            0.3f);
        if (Config.Radar.circleStyle) {
            drawList->AddCircleFilled(radarCenter, static_cast<float>(radarSize) / 2.0f, backgroundColor, 48);
            if (Config.Radar.showWaves) {
                for (int i = 1; i <= 5; i++) {
                    float radius = (static_cast<float>(radarSize) / 2.0f) * (0.2f * static_cast<float>(i));
                    drawList->AddCircle(radarCenter, radius, ImColor(1.0f, 1.0f, 1.0f, 0.7f), 36, 1.0f);
                }
            }
        } else {
            float rounding = static_cast<float>(radarSize) * 0.05f;
            drawList->AddRectFilled(radarPos, ImVec2(radarPos.x + static_cast<float>(radarSize), radarPos.y + static_cast<float>(radarSize)), backgroundColor, rounding);
            if (Config.Radar.showWaves) {
                float animOffset = 0.0f;
                if (Config.Radar.animateWaves) {
                    animOffset = sin(animationTime * 2.0f * static_cast<float>(M_PI)) * 0.05f;
                }
                for (int i = 1; i <= 5; i++) {
                    float baseRadius = (radarSize / 2) * (0.2f * i);
                    float radius = Config.Radar.animateWaves ?
                        baseRadius * (1.0f + (animOffset * (i / 5.0f))) :
                        baseRadius;
                    drawList->AddCircle(
                        radarCenter,
                        radius,
                        ImColor(1.0f, 1.0f, 1.0f, 0.5f),
                        48,
                        1.0f);
                }
            }
        }
        auto localplayer = C_Five.GetLocalPlayerInfo();
        float playerYaw = GetPlayerHeading();
        float radarRange = (float)Config.Radar.range;
        if (Config.Radar.showPlayers) {
            ImColor enemyColor = ImColor(
                Config.Radar.enemyColor[0],
                Config.Radar.enemyColor[1],
                Config.Radar.enemyColor[2],
                Config.Radar.enemyColor[3]);
            ImColor friendColor = ImColor(
                Config.Radar.friendColor[0],
                Config.Radar.friendColor[1],
                Config.Radar.friendColor[2],
                Config.Radar.friendColor[3]);
            Cheat::C_Five.GetLockLists().lock();
            for (auto& entity : Cheat::C_Five.GetEntitiyList()) {
                if (entity.StaticInfo.bIsLocalPlayer) continue;
                if (entity.Distance > radarRange) continue;
                float x, y;
                CalcRadarPoint(entity.Cordinates, &x, &y, radarRange, static_cast<float>(radarSize), radarCenter, playerYaw);
                ImColor entityColor = entity.IsFriend ? friendColor : enemyColor;
                drawList->AddCircleFilled(ImVec2(x, y), 5.0f, entityColor);
                if (Config.Radar.showNames && !entity.StaticInfo.Name.empty()) {
                    drawList->AddText(ImVec2(x + 6.0f, y - 5.0f), ImColor(0.0f, 0.0f, 0.0f, 0.5f), entity.StaticInfo.Name.c_str());
                    drawList->AddText(ImVec2(x + 5.0f, y - 6.0f), ImColor(1.0f, 1.0f, 1.0f, 1.0f), entity.StaticInfo.Name.c_str());
                }
            }
            Cheat::C_Five.GetLockLists().unlock();
        }
        if (Config.Radar.showVehicles) {
            ImColor vehicleColor = ImColor(
                Config.Radar.vehicleColor[0],
                Config.Radar.vehicleColor[1],
                Config.Radar.vehicleColor[2],
                Config.Radar.vehicleColor[3]);
            Cheat::C_Five.GetLockLists().lock();
            for (auto& vehicle : Cheat::C_Five.GetVehicleLists()) {
                if (vehicle.Distance > radarRange) continue;
                float x, y;
                CalcRadarPoint(vehicle.Cordinates, &x, &y, radarRange, static_cast<float>(radarSize), radarCenter, playerYaw);
                float rectSize = 6.0f;
                drawList->AddRectFilled(
                    ImVec2(x - rectSize / 2, y - rectSize / 2),
                    ImVec2(x + rectSize / 2, y + rectSize / 2),
                    vehicleColor,
                    1.5f);
                if (!vehicle.Name.empty()) {
                    std::string idText = "ID:" + std::to_string(vehicle.ID);
                    std::string modelText = "";
                    if (Config.Radar.showNames) {
                        modelText = vehicle.Name;
                    }
                    drawList->AddText(ImVec2(x + 6, y - 5), ImColor(0.0f, 0.0f, 0.0f, 0.5f), idText.c_str());
                    drawList->AddText(ImVec2(x + 5, y - 6), ImColor(1.0f, 1.0f, 1.0f, 1.0f), idText.c_str());
                    if (!modelText.empty()) {
                        drawList->AddText(ImVec2(x + 6, y + 5), ImColor(0.0f, 0.0f, 0.0f, 0.5f), modelText.c_str());
                        drawList->AddText(ImVec2(x + 5, y + 4), ImColor(0.8f, 0.8f, 0.8f, 1.0f), modelText.c_str());
                    }
                }
            }
            Cheat::C_Five.GetLockLists().unlock();
        }
        drawList->AddCircleFilled(
            radarCenter,
            10.0f,
            ImColor(1.0f, 1.0f, 1.0f, 0.5f));
        drawList->AddCircle(
            radarCenter,
            10.0f,
            ImColor(1.0f, 1.0f, 1.0f, 0.7f),
            32,
            2.0f);
    }

    void DrawDraggableRadar() {
        if (!Config.Radar.enable) return;
        DrawRadar(ImGui::GetBackgroundDrawList());
    }

    void run() {
        if (Config.Radar.enable) {
            DrawDraggableRadar();
        }
    }
}
}
