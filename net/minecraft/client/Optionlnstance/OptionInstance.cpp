// OptionInstance.cpp
#include "OptionInstance.h"

namespace Minecraft::Client {
    template<typename T>
    bool OptionInstance<T>::SetValue(const T& value) const {
        if (!IsValid()) return false;

        try {
            JNIEnv* env = GetEnv();
            jobject valueObj = /* конвертация T в jobject */;
            env->SetObjectField(
                GetInstance(),
                OptionClass.GetFieldID("value"),
                valueObj
            );
            return true;
        } 
        catch (...) {
            return false;
        }
    }

    template<typename T>
    Java::Optional<T> OptionInstance<T>::GetValue() const {
        if (!IsValid()) return Java::Optional<T>(nullptr, GetEnv());
        
        JNIEnv* env = GetEnv();
        jobject value = env->GetObjectField(
            GetInstance(),
            OptionClass.GetFieldID("value")
        );
        
        return Java::Optional<T>(value, env);
    }

    // Явные инстанциации для поддерживаемых типов
    template class OptionInstance<bool>;
    template class OptionInstance<int>;
    template class OptionInstance<float>;
    template class OptionInstance<std::string>;
}