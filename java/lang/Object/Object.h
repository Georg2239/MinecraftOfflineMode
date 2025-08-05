// Object.h
#pragma once
#include <iostream>
#include "../../../Ripterms/Ripterms.h"
#include "../../../Ripterms/JavaClass/JavaClass.h"

class Object {
public:
    // Constructors
    Object(jobject instance, JNIEnv* env = Ripterms::p_env, bool global = false);
    Object(const Object& other);
    Object(JNIEnv* env = Ripterms::p_env, bool global = false);
    ~Object();

    // Assignment operators
    Object& operator=(const Object& other);
    Object& operator=(jobject instance);
    operator jobject() const;

    // Reference management
    void setInstance(jobject instance, JNIEnv* env = nullptr);
    void clear();
    Object& makeGlobal();
    
    // Comparison operations
    bool isSameObject(const Object& other) const;  // Reference equality
    bool instanceOf(jclass classRef) const;
    bool equals(const Object& other) const;       // Content equality
    
    // State checks
    bool isValid() const;
    const jobject& getInstance() const;
    
    // Environment management
    void setEnv(JNIEnv* env);

protected:
    inline static Ripterms::JavaClassV2 ObjectClass{ "java/lang/Object" };
    JNIEnv* env = Ripterms::p_env;
    jobject instance = nullptr;
    bool isGlobal = false;

private:
    void cleanup();
    void copyFrom(const Object& other);
};