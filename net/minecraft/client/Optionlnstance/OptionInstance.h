// OptionInstance.h
#pragma once
#include "core/java/lang/Object.h"
#include "core/java/util/Optional.h"

namespace Minecraft::Client {
    template<typename T>
    class OptionInstance : public Java::Object {
    public:
        using Java::Object::Object;

        // Установка значения опции
        bool SetValue(const T& value) const;

        // Получение текущего значения
        Java::Optional<T> GetValue() const;

        // Получение значения по умолчанию
        T GetDefaultValue() const;

        // Сброс к значению по умолчанию
        bool ResetToDefault() const;

        // Проверка валидности
        bool IsValid() const { return GetInstance() != nullptr; }

        // Получение имени опции
        std::string GetName() const;

    protected:
        inline static Java::ClassV2 OptionClass {
            "net/minecraft/client/OptionInstance"
        };
    };
}