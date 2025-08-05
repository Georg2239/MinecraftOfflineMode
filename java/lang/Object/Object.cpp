// Object.cpp
#include "Object.h"
#include "../String/String.h"

Object::Object(jobject instance, JNIEnv* env, bool global) 
    : env(env), isGlobal(global) 
{
    setInstance(instance, env);
}

Object::Object(const Object& other) 
{
    copyFrom(other);
}

Object::Object(JNIEnv* env, bool global) 
    : env(env), isGlobal(global) 
{
}

Object::~Object() 
{
    cleanup();
}

Object& Object::operator=(const Object& other) 
{
    if (this != &other) {
        cleanup();
        copyFrom(other);
    }
    return *this;
}

Object& Object::operator=(jobject instance) 
{
    setInstance(instance, nullptr);
    return *this;
}

Object::operator jobject() const 
{
    return getInstance();
}

void Object::setInstance(jobject instance, JNIEnv* env) 
{
    cleanup();
    
    if (env) {
        this->env = env;
    } else if (!this->env) {
        this->env = Ripterms::p_env;
    }

    if (instance) {
        this->instance = isGlobal ? this->env->NewGlobalRef(instance) : instance;
    }
}

bool Object::isSameObject(const Object& other) const 
{
    if (instance == other.instance) {
        return true;
    }
    if (instance && other.instance) {
        return env->IsSameObject(instance, other.instance) == JNI_TRUE;
    }
    return false;
}

bool Object::instanceOf(jclass classRef) const 
{
    return isValid() && classRef && 
           env->IsInstanceOf(instance, classRef) == JNI_TRUE;
}

bool Object::equals(const Object& other) const 
{
    if (isSameObject(other)) {
        return true;
    }
    if (isValid() && other.isValid()) {
        return env->CallBooleanMethod(
            instance, 
            ObjectClass.getMethodID("equals"), 
            other.instance
        ) == JNI_TRUE;
    }
    return false;
}

bool Object::isValid() const 
{
    return instance != nullptr;
}

void Object::clear() 
{
    cleanup();
}

const jobject& Object::getInstance() const 
{
    return instance;
}

Object& Object::makeGlobal() 
{
    if (!isGlobal && instance) {
        jobject globalRef = env->NewGlobalRef(instance);
        cleanup();
        instance = globalRef;
        isGlobal = true;
    }
    return *this;
}

void Object::setEnv(JNIEnv* env) 
{
    this->env = env;
}

void Object::cleanup() 
{
    if (!Ripterms::p_env) return; // Process termination scenario
    
    if (instance) {
        if (isGlobal) {
            env->DeleteGlobalRef(instance);
        } else {
            env->DeleteLocalRef(instance);
        }
        instance = nullptr;
    }
}

void Object::copyFrom(const Object& other) 
{
    env = other.env;
    isGlobal = other.isGlobal;
    
    if (other.instance) {
        instance = isGlobal ? env->NewGlobalRef(other.instance) : other.instance;
    } else {
        instance = nullptr;
    }
}