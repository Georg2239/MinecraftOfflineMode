// String.h
#pragma once
#include "../Object/Object.h"
#include <string>
#include <memory>

class String : public Object {
public:
    using Object::Object;
    
    // Constructors
    String(const std::string& str, JNIEnv* env = Ripterms::p_env);
    String(const char* str, JNIEnv* env = Ripterms::p_env);
    
    // String operations
    int length() const;
    int utf8Length() const;
    std::string toString() const;
    
protected:
    inline static Ripterms::JavaClassV2 StringClass{ "java/lang/String" };
    
private:
    void validateInstance() const;
};