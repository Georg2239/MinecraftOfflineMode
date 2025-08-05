// Collection.cpp
#include "Collection.h"
#include <stdexcept>

void Collection::checkState() const {
    if (!instance || !env) {
        throw std::runtime_error("Invalid Collection state");
    }
}

bool Collection::add(const Object& element) {
    checkState();
    return env->CallBooleanMethod(
        instance,
        CollectionClass.getMethodID("add"),
        element.getInstance()
    ) == JNI_TRUE;
}

bool Collection::addAll(const Collection& other) {
    checkState();
    other.checkState();
    return env->CallBooleanMethod(
        instance,
        CollectionClass.getMethodID("addAll"),
        other.getInstance()
    ) == JNI_TRUE;
}

bool Collection::remove(const Object& element) {
    checkState();
    return env->CallBooleanMethod(
        instance,
        CollectionClass.getMethodID("remove"),
        element.getInstance()
    ) == JNI_TRUE;
}

bool Collection::removeAll(const Collection& other) {
    checkState();
    other.checkState();
    return env->CallBooleanMethod(
        instance,
        CollectionClass.getMethodID("removeAll"),
        other.getInstance()
    ) == JNI_TRUE;
}

bool Collection::retainAll(const Collection& other) {
    checkState();
    other.checkState();
    return env->CallBooleanMethod(
        instance,
        CollectionClass.getMethodID("retainAll"),
        other.getInstance()
    ) == JNI_TRUE;
}

void Collection::clear() {
    if (!instance) return;
    env->CallVoidMethod(instance, CollectionClass.getMethodID("clear"));
}

bool Collection::contains(const Object& element) const {
    checkState();
    return env->CallBooleanMethod(
        instance,
        CollectionClass.getMethodID("contains"),
        element.getInstance()
    ) == JNI_TRUE;
}

bool Collection::containsAll(const Collection& other) const {
    checkState();
    other.checkState();
    return env->CallBooleanMethod(
        instance,
        CollectionClass.getMethodID("containsAll"),
        other.getInstance()
    ) == JNI_TRUE;
}

bool Collection::isEmpty() const {
    checkState();
    return env->CallBooleanMethod(
        instance,
        CollectionClass.getMethodID("isEmpty")
    ) == JNI_TRUE;
}

size_t Collection::size() const {
    checkState();
    return static_cast<size_t>(
        env->CallIntMethod(instance, CollectionClass.getMethodID("size"))
    );
}

template<class T>
std::vector<T> Collection::toVector() const {
    checkState();
    
    jobjectArray array = static_cast<jobjectArray>(
        env->CallObjectMethod(instance, CollectionClass.getMethodID("toArray"))
    );
    if (!array) return {};

    const jsize length = env->GetArrayLength(array);
    std::vector<T> result;
    result.reserve(length);

    for (jsize i = 0; i < length; ++i) {
        jobject element = env->GetObjectArrayElement(array, i);
        result.emplace_back(element, env);
        env->DeleteLocalRef(element);
    }

    env->DeleteLocalRef(array);
    return result;
}

template<class Func>
void Collection::forEach(Func&& func) const {
    checkState();
    
    jobject iterator = env->CallObjectMethod(
        instance,
        CollectionClass.getMethodID("iterator")
    );
    if (!iterator) return;

    jclass iteratorClass = env->GetObjectClass(iterator);
    jmethodID hasNext = env->GetMethodID(iteratorClass, "hasNext", "()Z");
    jmethodID next = env->GetMethodID(iteratorClass, "next", "()Ljava/lang/Object;");

    while (env->CallBooleanMethod(iterator, hasNext) == JNI_TRUE) {
        jobject element = env->CallObjectMethod(iterator, next);
        func(Object(element, env));
        env->DeleteLocalRef(element);
    }

    env->DeleteLocalRef(iteratorClass);
    env->DeleteLocalRef(iterator);
}