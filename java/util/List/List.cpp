// List.cpp
#include "List.h"
#include <stdexcept>

List List::create(JNIEnv* env) 
{
    if (!env) env = Ripterms::p_env;
    if (!env) throw std::runtime_error("JNIEnv is null");
    
    jclass arrayListClass = env->FindClass("java/util/ArrayList");
    if (!arrayListClass) throw std::runtime_error("ArrayList class not found");
    
    jmethodID constructor = env->GetMethodID(arrayListClass, "<init>", "()V");
    if (!constructor) throw std::runtime_error("ArrayList constructor not found");
    
    jobject listObj = env->NewObject(arrayListClass, constructor);
    env->DeleteLocalRef(arrayListClass);
    
    if (!listObj) throw std::runtime_error("Failed to create ArrayList instance");
    
    return List(listObj, env);
}

void List::checkIndex(int index) const 
{
    if (!isValid()) throw std::runtime_error("Invalid List instance");
    if (index < 0 || index >= size()) {
        throw std::out_of_range("List index out of bounds");
    }
}

Object List::get(int index) const 
{
    checkIndex(index);
    jobject element = env->CallObjectMethod(
        instance, 
        ListClass.getMethodID("get"), 
        static_cast<jint>(index)
    );
    return Object(element, env);
}

Object List::set(int index, const Object& element) 
{
    checkIndex(index);
    jobject oldElement = env->CallObjectMethod(
        instance,
        ListClass.getMethodID("set"),
        static_cast<jint>(index),
        element.getInstance()
    );
    return Object(oldElement, env);
}

void List::add(int index, const Object& element) 
{
    if (!isValid()) throw std::runtime_error("Invalid List instance");
    if (index < 0 || index > size()) {  // Note: can add at size() position
        throw std::out_of_range("List index out of bounds");
    }
    env->CallVoidMethod(
        instance,
        ListClass.getMethodID("add"),
        static_cast<jint>(index),
        element.getInstance()
    );
}

Object List::remove(int index) 
{
    checkIndex(index);
    jobject removed = env->CallObjectMethod(
        instance,
        ListClass.getMethodID("remove"),
        static_cast<jint>(index)
    );
    return Object(removed, env);
}

int List::indexOf(const Object& element) const 
{
    if (!isValid()) return -1;
    return env->CallIntMethod(
        instance,
        ListClass.getMethodID("indexOf"),
        element.getInstance()
    );
}

int List::lastIndexOf(const Object& element) const 
{
    if (!isValid()) return -1;
    return env->CallIntMethod(
        instance,
        ListClass.getMethodID("lastIndexOf"),
        element.getInstance()
    );
}

List List::subList(int fromIndex, int toIndex) const 
{
    if (!isValid()) throw std::runtime_error("Invalid List instance");
    if (fromIndex < 0 || toIndex > size() || fromIndex > toIndex) {
        throw std::out_of_range("Invalid subList range");
    }
    jobject subList = env->CallObjectMethod(
        instance,
        ListClass.getMethodID("subList"),
        static_cast<jint>(fromIndex),
        static_cast<jint>(toIndex)
    );
    return List(subList, env);
}

void List::sort(JNIEnv* env) 
{
    if (!isValid()) throw std::runtime_error("Invalid List instance");
    if (!env) env = this->env;
    
    jclass collectionsClass = env->FindClass("java/util/Collections");
    jmethodID sortMethod = env->GetStaticMethodID(
        collectionsClass, 
        "sort", 
        "(Ljava/util/List;)V"
    );
    env->CallStaticVoidMethod(collectionsClass, sortMethod, instance);
    env->DeleteLocalRef(collectionsClass);
}