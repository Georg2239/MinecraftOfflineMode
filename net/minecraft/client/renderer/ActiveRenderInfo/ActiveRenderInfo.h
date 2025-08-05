// ActiveRenderInfo.h
#pragma once
#include "core/java/lang/Object.h"
#include "core/java/nio/FloatBuffer.h"
#include "math/Matrix4x4.h"
#include "math/Vector3d.h"

namespace Minecraft::Render {
    class ActiveRenderInfo {
    public:
        // Получение матриц из OpenGL
        static FloatBuffer GetModelViewMatrix(JNIEnv* env = nullptr);
        static FloatBuffer GetProjectionMatrix(JNIEnv* env = nullptr);
        
        // Обновление кэшированных значений
        static bool UpdateCache(JNIEnv* env = nullptr);
        
        // Получение кэшированных значений
        static const Math::Matrix4x4& GetCachedModelView();
        static const Math::Matrix4x4& GetCachedProjection();
        static const Math::Vector3d& GetCachedCameraPosition();
        
        // Установка кастомных матриц (для хуков)
        static void OverrideModelView(const Math::Matrix4x4& matrix);
        static void OverrideProjection(const Math::Matrix4x4& matrix);
        
        // Утилиты для работы с координатами
        static Math::Vector3d WorldToScreen(const Math::Vector3d& worldPos);
        static Math::Vector3d ScreenToWorld(const Math::Vector3d& screenPos);

    private:
        inline static Java::ClassV2 RenderInfoClass {
            "net/minecraft/client/renderer/ActiveRenderInfo"
        };
        
        // Кэшированные значения
        inline static Math::Matrix4x4 modelViewMatrix {};
        inline static Math::Matrix4x4 projectionMatrix {};
        inline static Math::Vector3d cameraPosition {};
        inline static bool matricesOverridden = false;
    };
}