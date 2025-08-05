// GuiScreen.cpp
#include "GuiScreen.h"

namespace Minecraft::Client {
    void GuiScreen::DrawScreen(int mouseX, int mouseY, float partialTicks) const {
        if (!IsValid()) return;
        JNIEnv* env = GetEnv();
        env->CallVoidMethod(GetInstance(), 
                          GuiScreenClass.GetMethodID("drawScreen"),
                          mouseX, mouseY, partialTicks);
    }

    Java::List GuiScreen::GetButtonList() const {
        if (!IsValid()) return Java::List(nullptr, GetEnv());
        
        // Для разных версий Minecraft могут быть разные названия поля
        if (GameVersion::Current() >= GameVersion::V1_14) {
            return Java::List(
                GetEnv()->GetObjectField(
                    GetInstance(),
                    GuiScreenClass.GetFieldID("buttons")),
                GetEnv()
            );
        }
        return Java::List(
            GetEnv()->GetObjectField(
                GetInstance(),
                GuiScreenClass.GetFieldID("buttonList")),
            GetEnv()
        );
    }

    // Реализации остальных методов...
    bool GuiScreen::DoesGuiPauseGame() const {
        if (!IsValid()) return false;
        return GetEnv()->CallBooleanMethod(
            GetInstance(),
            GuiScreenClass.GetMethodID("doesGuiPauseGame")
        );
    }
}