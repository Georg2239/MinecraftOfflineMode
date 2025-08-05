// Double.h
#pragma once
#include "../Object/Object.h"

class Double : public Object {
public:
    using Object::Object;

    // Creates a new Java Double object
    static Double create(double value, JNIEnv* env = Ripterms::p_env);
    
    // Gets the primitive double value
    double value() const;

protected:
    inline static Ripterms::JavaClassV2 DoubleClass{ "java/lang/Double" };
};