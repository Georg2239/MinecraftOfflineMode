// Double.cpp
#include "Double.h"

Double Double::create(double value, JNIEnv* env)
{
    if (!env) return Double(nullptr, env);
    
    jclass doubleClass = DoubleClass.get_jclass(env);
    jmethodID constructor = DoubleClass.getMethodID("<init>");
    
    jobject doubleObj = env->NewObject(doubleClass, constructor, static_cast<jdouble>(value));
    return Double(doubleObj, env);
}

double Double::value() const
{
    if (!instance) return 0.0;
    
    jmethodID method = DoubleClass.getMethodID("doubleValue");
    return static_cast<double>(env->CallDoubleMethod(instance, method));
}