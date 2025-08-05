// FloatBuffer.h
#pragma once
#include "../../lang/Object/Object.h"
#include "../../../Ripterms/Maths/Maths.h"
#include <vector>

class FloatBuffer : public Object {
public:
    using Object::Object;
    
    // Element access
    float get(int index) const;
    float operator[](int index) const;
    
    // Bulk operations
    std::vector<float> getArray() const;
    void put(int index, float value);
    
    // Conversion operations
    Ripterms::Maths::Matrix toMatrix(int rows, int cols) const;
    Ripterms::Maths::Vector toVector() const;
    
    // Buffer properties
    int capacity() const;
    int position() const;
    bool isDirect() const;
    
protected:
    inline static Ripterms::JavaClassV2 FloatBufferClass{ "java/nio/FloatBuffer" };
    
private:
    void checkIndex(int index) const;
    void checkState() const;
};