// GuiScreen.h
#pragma once
#include "core/java/lang/Object.h"
#include "core/java/util/List.h"

namespace Minecraft::Client {
    class GuiScreen : public Java::Object {
    public:
        using Java::Object::Object;

        // Проверка валидности GUI
        bool IsValid() const { return GetInstance() != nullptr; }

        // Основные методы GUI
        void DrawScreen(int mouseX, int mouseY, float partialTicks) const;
        void KeyTyped(char typedChar, int keyCode) const;
        void MouseClicked(int mouseX, int mouseY, int mouseButton) const;
        void MouseReleased(int mouseX, int mouseY, int mouseButton) const;
        void MouseDragged(int mouseX, int mouseY, int clickedMouseButton, 
                         long timeSinceLastClick) const;

        // Управление элементами
        Java::List GetButtonList() const;
        void AddButton(Java::Object button) const;
        void RemoveButton(Java::Object button) const;

        // Состояние экрана
        bool DoesGuiPauseGame() const;
        bool IsIngameMenu() const;

    protected:
        inline static Java::ClassV2 GuiScreenClass {
            "net/minecraft/client/gui/GuiScreen"
        };
    };
}