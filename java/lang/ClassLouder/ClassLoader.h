// ClassLoader.h
#pragma once
#include "../Object/Object.h"
#include <string>

class ClassLoader : public Object {
public:
    using Object::Object;
    
    // Jar loading operations
    bool loadFromJar(const void* jarData, size_t dataSize);
    bool defineClass(const jbyte* classData, jsize size);
    
    // Class operations
    jclass locateClass(const std::string& className) const;
    
    // Factory methods
    static ClassLoader create(JNIEnv* env = Ripterms::p_env);
    static ClassLoader getGameClassLoader(JNIEnv* env = Ripterms::p_env);
    
private:
    bool processJarEntry(mz_zip_archive& archive, mz_uint fileIndex);
};