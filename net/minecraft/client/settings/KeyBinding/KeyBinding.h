// KeyBinding.h
#pragma once
#include "core/java/lang/Object.h"
#include <string>

namespace Minecraft::Client {
    class KeyBinding : public Java::Object {
    public:
        using Java::Object::Object;

        // Состояние клавиши
        bool IsPressed() const;
        bool IsKeyDown() const;
        void SetPressed(bool pressed) const;
        
        // Время нажатия
        int GetPressTime() const;
        void SetPressTime(int ticks) const;
        
        // Информация о привязке
        int GetKeyCode() const;
        std::string GetKeyDescription() const;
        std::string GetKeyCategory() const;
        
        // Конфликты клавиш
        bool HasKeyConflict() const;
        
        // Проверка валидности
        bool IsValid() const { return GetInstance() != nullptr; }

    protected:
        inline static Java::ClassV2 BindingClass {
            "net/minecraft/client/settings/KeyBinding"
        };
    };
}