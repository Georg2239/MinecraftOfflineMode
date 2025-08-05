// System.cpp
#include "System.h"
#include <stdexcept>

void System::checkJNIEnv(JNIEnv* env) {
    if (!env) {
        throw std::runtime_error("JNIEnv is null");
    }
}

void System::gc(JNIEnv* env) {
    checkJNIEnv(env);
    jclass systemClass = SystemClass.get_jclass(env);
    jmethodID gcMethod = SystemClass.getMethodID("gc");
    env->CallStaticVoidMethod(systemClass, gcMethod);
}

int64_t System::currentTimeMillis(JNIEnv* env) {
    checkJNIEnv(env);
    jclass systemClass = SystemClass.get_jclass(env);
    jmethodID method = SystemClass.getMethodID("currentTimeMillis");
    return env->CallStaticLongMethod(systemClass, method);
}

int64_t System::nanoTime(JNIEnv* env) {
    checkJNIEnv(env);
    jclass systemClass = SystemClass.get_jclass(env);
    jmethodID method = SystemClass.getMethodID("nanoTime");
    return env->CallStaticLongMethod(systemClass, method);
}

std::string System::getProperty(const std::string& key, JNIEnv* env) {
    checkJNIEnv(env);
    jclass systemClass = SystemClass.get_jclass(env);
    jmethodID method = SystemClass.getMethodID("getProperty");
    
    jstring keyStr = env->NewStringUTF(key.c_str());
    jstring result = (jstring)env->CallStaticObjectMethod(
        systemClass, 
        method, 
        keyStr
    );
    
    env->DeleteLocalRef(keyStr);
    
    if (!result) return "";
    
    const char* chars = env->GetStringUTFChars(result, nullptr);
    std::string property(chars);
    env->ReleaseStringUTFChars(result, chars);
    env->DeleteLocalRef(result);
    
    return property;
}