#include <iostream>
#include <memory>
#include <utility>
using namespace std;
template<typename T>
class sharedPtr {
	T* ptr;
	size_t* refCount;

    void clear() {
        if (refCount) {
            (*refCount)--;
            if (*refCount == 0) {
                delete ptr;
                delete refCount;
                cout << "Deleted managed object" << endl;
            }
        }
    }
public:
sharedPtr() : ptr(nullptr), refCount(nullptr){}
sharedPtr(T* ptr) : ptr(ptr), refCount(new size_t(1)) {}
sharedPtr(const sharedPtr& other) {
    ptr = other.ptr;
    refCount = other.refCount;
    if (ptr)
        ++(*refCount);
}
~sharedPtr() {
    clear();
}

sharedPtr& operator=(const sharedPtr& other) {
    if (this != &other) {
        clear();

        ptr = other.ptr;
        refCount = other.refCount;
        if (ptr)
            ++(*refCount);
    }
    return *this;
}

sharedPtr& operator=(nullptr_t) {
        clear();

        ptr = nullptr;
        refCount = nullptr; 
        return *this;
}

T& operator*() const { return *ptr; }
T* operator->() const { return ptr; }
size_t use_count() const { return ptr ? *refCount : 0; }
bool unique() const { return use_count() == 1; }
};
int main() {
    sharedPtr<int> ptr1(new int(24));
    sharedPtr<int> ptr2 = ptr1;
    cout << *ptr1 << " ref: " << ptr1.use_count() << endl;
    ptr2 = nullptr;
    cout << "After ptr2=nullptr, count: " << ptr1.use_count() << endl;
}