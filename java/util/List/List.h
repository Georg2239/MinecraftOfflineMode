// List.h
#pragma once
#include "../Collection/Collection.h"

class List : public Collection {
public:
    using Collection::Collection;
    
    // Factory method
    static List create(JNIEnv* env = Ripterms::p_env);
    
    // List-specific operations
    Object get(int index) const;
    Object set(int index, const Object& element);
    void add(int index, const Object& element);
    Object remove(int index);
    int indexOf(const Object& element) const;
    int lastIndexOf(const Object& element) const;
    List subList(int fromIndex, int toIndex) const;
    
    // Sorting
    void sort(JNIEnv* env = Ripterms::p_env);
    
protected:
    inline static Ripterms::JavaClassV2 ListClass{ "java/util/List" };
    
private:
    void checkIndex(int index) const;
};