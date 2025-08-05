// System.h
#pragma once
#include "../Object/Object.h"

class System : public Object {
public:
    using Object::Object;
    
    // Memory management
    static void gc(JNIEnv* env = Ripterms::p_env);
    
    // Time operations
    static int64_t currentTimeMillis(JNIEnv* env = Ripterms::p_env);
    static int64_t nanoTime(JNIEnv* env = Ripterms::p_env);
    
    // System properties
    static std::string getProperty(const std::string& key, JNIEnv* env = Ripterms::p_env);
    
protected:
    inline static Ripterms::JavaClassV2 SystemClass{ "java/lang/System" };
    
private:
    static void checkJNIEnv(JNIEnv* env);
};