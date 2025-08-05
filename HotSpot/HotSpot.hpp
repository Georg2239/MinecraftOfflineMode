// HotSpot.hpp
#pragma once

#include <cstdint>
#include <string>
#include <JNI/jni.h>

namespace HotSpot {

    // Базовые структуры данных JVM
    typedef struct {
        const char* typeName;
        const char* fieldName;
        const char* typeString;
        int32_t isStatic;
        uint64_t offset;
        void* address;
    } VMStructEntry;

    typedef struct {
        const char* typeName;
        const char* superclassName;
        int32_t isOopType;
        int32_t isIntegerType;
        int32_t isUnsigned;
        uint64_t size;
    } VMTypeEntry;

    // Основные классы для работы с JVM
    class Symbol {
    public:
        std::string toString();
    };

    class Method {
    public:
        std::string getName();
        std::string getSignature();
        bool isNative();
        void* getNativeEntry();
    };

    class Klass {
    public:
        Symbol* getName();
        Method* findMethod(const std::string& name, const std::string& sig);
    };

    class Thread {
    public:
        JNIEnv* getEnv();
        void suspend();
        void resume();
    };

    // Инициализация HotSpot
    bool initialize();

    // Утилиты для работы с памятью
    namespace Memory {
        void* read(void* addr, size_t size);
        void write(void* addr, void* data, size_t size);
    }

    // Безопасные методы взаимодействия
    namespace Safety {
        bool validatePointer(void* ptr);
        bool isReadable(void* ptr, size_t size);
    }
}