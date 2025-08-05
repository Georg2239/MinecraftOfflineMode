// ClassLoader.cpp
#include "ClassLoader.h"
#include <miniz/miniz.h>
#include <iostream>
#include <algorithm>

bool ClassLoader::loadFromJar(const void* jarData, size_t dataSize) 
{
    mz_zip_archive archive{};
    if (!mz_zip_reader_init_mem(&archive, jarData, dataSize, 0)) {
        std::cerr << "Invalid JAR file format" << std::endl;
        return false;
    }

    bool success = true;
    const mz_uint fileCount = mz_zip_reader_get_num_files(&archive);
    
    for (mz_uint i = 0; i < fileCount; ++i) {
        if (!processJarEntry(archive, i)) {
            success = false;
            break;
        }
    }

    mz_zip_reader_end(&archive);
    return success;
}

bool ClassLoader::processJarEntry(mz_zip_archive& archive, mz_uint fileIndex) 
{
    if (mz_zip_reader_is_file_a_directory(&archive, fileIndex)) {
        return true;
    }

    char filenameBuffer[256]{};
    mz_zip_reader_get_filename(&archive, fileIndex, filenameBuffer, sizeof(filenameBuffer));
    
    std::string filename(filenameBuffer);
    if (filename.size() < 6 || filename.substr(filename.size() - 6) != ".class") {
        return true;
    }

    size_t classSize = 0;
    unsigned char* classData = static_cast<unsigned char*>(
        mz_zip_reader_extract_to_heap(&archive, fileIndex, &classSize, 0));
    
    if (!classData) {
        std::cerr << "Failed to extract class: " << filename << std::endl;
        return false;
    }

    const bool defineSuccess = defineClass(reinterpret_cast<jbyte*>(classData), static_cast<jsize>(classSize));
    mz_free(classData);
    
    return defineSuccess;
}

bool ClassLoader::defineClass(const jbyte* classData, jsize size) 
{
    jclass javaClass = env->DefineClass(nullptr, instance, classData, size);
    if (!javaClass) {
        std::cerr << "Class definition failed" << std::endl;
        if (env->ExceptionCheck() == JNI_TRUE) {
            env->ExceptionDescribe();
            env->ExceptionClear();
        }
        return false;
    }
    env->DeleteLocalRef(javaClass);
    return true;
}

jclass ClassLoader::locateClass(const std::string& className) const 
{
    static jmethodID findMethod = nullptr;
    if (!findMethod) {
        jclass loaderClass = env->FindClass("java/lang/ClassLoader");
        findMethod = env->GetMethodID(loaderClass, "findClass", "(Ljava/lang/String;)Ljava/lang/Class;");
        env->DeleteLocalRef(loaderClass);
    }

    jstring nameStr = env->NewStringUTF(className.c_str());
    jclass foundClass = static_cast<jclass>(env->CallObjectMethod(instance, findMethod, nameStr));
    env->DeleteLocalRef(nameStr);
    
    return foundClass;
}

ClassLoader ClassLoader::create(JNIEnv* env) 
{
    jclass urlClass = env->FindClass("java/net/URL");
    jmethodID urlCtor = env->GetMethodID(urlClass, "<init>", "(Ljava/lang/String;)V");
    
    jstring urlStr = env->NewStringUTF("file://dummy.path/");
    jobject url = env->NewObject(urlClass, urlCtor, urlStr);
    jobjectArray urls = env->NewObjectArray(1, urlClass, url);
    
    jclass loaderClass = env->FindClass("java/net/URLClassLoader");
    jmethodID loaderCtor = env->GetMethodID(loaderClass, "<init>", "([Ljava/net/URL;)V");
    jobject loader = env->NewObject(loaderClass, loaderCtor, urls);

    // Cleanup local references
    env->DeleteLocalRef(urlClass);
    env->DeleteLocalRef(urlStr);
    env->DeleteLocalRef(url);
    env->DeleteLocalRef(urls);
    env->DeleteLocalRef(loaderClass);
    
    return ClassLoader(loader, env);
}

ClassLoader ClassLoader::getGameClassLoader(JNIEnv* env) 
{
    jobject loader = nullptr;
    jint threadCount = 0;
    jthread* threads = nullptr;
    
    Ripterms::p_tienv->GetAllThreads(&threadCount, &threads);
    
    for (jint i = 0; i < threadCount; ++i) {
        jvmtiThreadInfo threadInfo{};
        Ripterms::p_tienv->GetThreadInfo(threads[i], &threadInfo);
        
        if (threadInfo.name && std::strcmp(threadInfo.name, "Client thread") == 0) {
            loader = threadInfo.context_class_loader;
            // Cleanup thread info
            Ripterms::p_tienv->Deallocate(reinterpret_cast<unsigned char*>(threadInfo.name));
            env->DeleteLocalRef(threadInfo.thread_group);
            break;
        }
        
        // Cleanup thread info if not the target thread
        Ripterms::p_tienv->Deallocate(reinterpret_cast<unsigned char*>(threadInfo.name));
        env->DeleteLocalRef(threadInfo.context_class_loader);
        env->DeleteLocalRef(threadInfo.thread_group);
    }
    
    // Cleanup thread array
    for (jint i = 0; i < threadCount; ++i) {
        env->DeleteLocalRef(threads[i]);
    }
    Ripterms::p_tienv->Deallocate(reinterpret_cast<unsigned char*>(threads));
    
    return ClassLoader(loader, env);
}