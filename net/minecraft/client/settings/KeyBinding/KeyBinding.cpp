// KeyBinding.cpp
#include "KeyBinding.h"

namespace Minecraft::Client {
    bool KeyBinding::IsPressed() const {
        if (!IsValid()) return false;
        return GetEnv()->GetBooleanField(
            GetInstance(),
            BindingClass.GetFieldID("pressed")
        ) == JNI_TRUE;
    }

    void KeyBinding::SetPressed(bool pressed) const {
        if (!IsValid()) return;
        GetEnv()->SetBooleanField(
            GetInstance(),
            BindingClass.GetFieldID("pressed"),
            pressed ? JNI_TRUE : JNI_FALSE
        );
    }

    int KeyBinding::GetKeyCode() const {
        if (!IsValid()) return 0;
        return GetEnv()->GetIntField(
            GetInstance(),
            BindingClass.GetFieldID("keyCode")
        );
    }

    std::string KeyBinding::GetKeyDescription() const {
        if (!IsValid()) return "";
        Java::String description(
            GetEnv()->GetObjectField(
                GetInstance(),
                BindingClass.GetFieldID("keyDescription")
            ),
            GetEnv()
        );
        return description.ToStdString();
    }

    // Реализации остальных методов...
}