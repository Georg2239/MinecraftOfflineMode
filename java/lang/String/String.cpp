// String.cpp
#include "String.h"
#include <vector>

String::String(const std::string& str, JNIEnv* env) 
    : Object(env ? env->NewStringUTF(str.c_str()) : nullptr, env)
{
    if (!env) throw std::runtime_error("JNIEnv is null");
}

String::String(const char* str, JNIEnv* env)
    : Object(env ? env->NewStringUTF(str) : nullptr, env) 
{
    if (!env) throw std::runtime_error("JNIEnv is null");
}

int String::length() const
{
    validateInstance();
    return env->GetStringLength(static_cast<jstring>(instance));
}

int String::utf8Length() const
{
    validateInstance();
    return env->GetStringUTFLength(static_cast<jstring>(instance));
}

std::string String::toString() const
{
    validateInstance();
    
    const jsize len = length();
    if (len == 0) return "";
    
    // Use vector for automatic memory management
    std::vector<char> buffer(utf8Length() + 1, 0);
    
    env->GetStringUTFRegion(
        static_cast<jstring>(instance), 
        0, 
        len, 
        buffer.data()
    );
    
    return std::string(buffer.data());
}

void String::validateInstance() const
{
    if (!instance || !env) {
        throw std::runtime_error("Invalid String instance");
    }
}