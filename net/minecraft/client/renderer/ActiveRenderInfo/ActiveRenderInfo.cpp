// ActiveRenderInfo.cpp
#include "ActiveRenderInfo.h"

namespace Minecraft::Render {
    FloatBuffer ActiveRenderInfo::GetModelViewMatrix(JNIEnv* env) {
        if (!env) env = Java::GetEnv();
        return FloatBuffer(
            env->GetStaticObjectField(
                RenderInfoClass.GetJClass(env),
                RenderInfoClass.GetFieldID("MODELVIEW")
            ),
            env
        );
    }

    bool ActiveRenderInfo::UpdateCache(JNIEnv* env) {
        try {
            if (!env) env = Java::GetEnv();
            
            // Получаем текущие матрицы
            if (!matricesOverridden) {
                modelViewMatrix = GetModelViewMatrix(env).ToMatrix4x4();
                projectionMatrix = GetProjectionMatrix(env).ToMatrix4x4();
            }
            
            // Получаем позицию камеры
            auto mc = MinecraftClient::GetInstance(env);
            if (mc.IsValid()) {
                auto entity = mc.GetRenderViewEntity();
                if (entity.IsValid()) {
                    cameraPosition = entity.GetRenderPosition(
                        mc.GetTimer().GetRenderPartialTicks()
                    );
                    return true;
                }
            }
            return false;
        }
        catch (...) {
            return false;
        }
    }

    Math::Vector3d ActiveRenderInfo::WorldToScreen(const Math::Vector3d& worldPos) {
        // Реализация преобразования мировых координат в экранные
        // с использованием кэшированных матриц
        // ...
    }
    
    // Реализации остальных методов...
}