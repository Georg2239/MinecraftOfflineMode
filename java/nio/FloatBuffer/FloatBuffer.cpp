// FloatBuffer.cpp
#include "FloatBuffer.h"
#include <stdexcept>

void FloatBuffer::checkState() const {
    if (!instance || !env) {
        throw std::runtime_error("Invalid FloatBuffer state");
    }
}

void FloatBuffer::checkIndex(int index) const {
    checkState();
    if (index < 0 || index >= capacity()) {
        throw std::out_of_range("FloatBuffer index out of range");
    }
}

float FloatBuffer::get(int index) const {
    checkIndex(index);
    return env->CallFloatMethod(
        instance, 
        FloatBufferClass.getMethodID("get"), 
        static_cast<jint>(index)
    );
}

float FloatBuffer::operator[](int index) const {
    return get(index);
}

void FloatBuffer::put(int index, float value) {
    checkIndex(index);
    env->CallFloatMethod(
        instance,
        FloatBufferClass.getMethodID("put"),
        static_cast<jint>(index),
        static_cast<jfloat>(value)
    );
}

std::vector<float> FloatBuffer::getArray() const {
    checkState();
    std::vector<float> result(capacity());
    for (int i = 0; i < capacity(); ++i) {
        result[i] = get(i);
    }
    return result;
}

Ripterms::Maths::Matrix FloatBuffer::toMatrix(int rows, int cols) const {
    checkState();
    if (rows * cols != capacity()) {
        throw std::invalid_argument("Matrix dimensions don't match buffer capacity");
    }
    
    Ripterms::Maths::Matrix result(rows, cols);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            result[i][j] = get(i * cols + j);
        }
    }
    return result;
}

Ripterms::Maths::Vector FloatBuffer::toVector() const {
    checkState();
    return Ripterms::Maths::Vector(getArray());
}

int FloatBuffer::capacity() const {
    checkState();
    return env->CallIntMethod(
        instance,
        FloatBufferClass.getMethodID("capacity")
    );
}

int FloatBuffer::position() const {
    checkState();
    return env->CallIntMethod(
        instance,
        FloatBufferClass.getMethodID("position")
    );
}

bool FloatBuffer::isDirect() const {
    checkState();
    return env->CallBooleanMethod(
        instance,
        FloatBufferClass.getMethodID("isDirect")
    ) == JNI_TRUE;
}