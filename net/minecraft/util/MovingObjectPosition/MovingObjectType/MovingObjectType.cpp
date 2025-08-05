// MovingObjectType.cpp
#include "MovingObjectType.h"

// Статические методы для получения стандартных типов
MovingObjectType MovingObjectType::MISS() {
    return getType("MISS", Ripterms::p_env);
}

MovingObjectType MovingObjectType::BLOCK() {
    return getType("BLOCK", Ripterms::p_env);
}

MovingObjectType MovingObjectType::ENTITY() {
    return getType("ENTITY", Ripterms::p_env);
}

// Метод получения типа по имени
MovingObjectType MovingObjectType::getType(const std::string& name, JNIEnv* env)
{
    if (!env) return MovingObjectType(nullptr, env);
    
    return MovingObjectType
    (
        env->GetStaticObjectField
        (
            MovingObjectTypeClass.get_jclass(env),
            MovingObjectTypeClass.getFieldID(name)
        ), 
        env
    );
}

// Методы проверки типа
bool MovingObjectType::isMiss() const {
    return equals(MISS());
}

bool MovingObjectType::isBlock() const {
    return equals(BLOCK());
}

bool MovingObjectType::isEntity() const {
    return equals(ENTITY());
}

// Сравнение типов
bool MovingObjectType::equals(const MovingObjectType& other) const
{
    if (!instance || !other.instance) return false;
    return env->IsSameObject(instance, other.instance);
}

// Получение строкового представления
std::string MovingObjectType::toString() const
{
    if (!instance) return "NULL";
    
    jmethodID toStringMethod = env->GetMethodID(
        MovingObjectTypeClass.get_jclass(env), 
        "toString", 
        "()Ljava/lang/String;"
    );
    
    jstring jstr = (jstring)env->CallObjectMethod(instance, toStringMethod);
    const char* chars = env->GetStringUTFChars(jstr, nullptr);
    std::string result(chars);
    env->ReleaseStringUTFChars(jstr, chars);
    env->DeleteLocalRef(jstr);
    
    return result;
}