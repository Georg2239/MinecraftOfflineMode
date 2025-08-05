// Collection.h
#pragma once
#include "../../lang/Object/Object.h"
#include <vector>
#include <type_traits>

class Collection : public Object {
public:
    using Object::Object;

    // Collection modification
    bool add(const Object& element);
    bool addAll(const Collection& other);
    bool remove(const Object& element);
    bool removeAll(const Collection& other);
    bool retainAll(const Collection& other);
    void clear();

    // Collection inspection
    bool contains(const Object& element) const;
    bool containsAll(const Collection& other) const;
    bool isEmpty() const;
    size_t size() const;

    // Conversion operations
    template<class T>
    std::vector<T> toVector() const;

    // Iteration support
    template<class Func>
    void forEach(Func&& func) const;

protected:
    inline static Ripterms::JavaClassV2 CollectionClass{ "java/util/Collection" };

private:
    void checkState() const;
};