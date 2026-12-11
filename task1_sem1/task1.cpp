#include <iostream>
#include <windows.h>
using namespace std;

template <typename T>
class UniquePtr {
private:
    T* ptr;

public:
    explicit UniquePtr(T* p) : ptr(p) {
    }

    ~UniquePtr() {
        delete ptr;
    }

    UniquePtr(const UniquePtr&) = delete;
    UniquePtr& operator=(const UniquePtr&) = delete;

    void reset(T* p) {
        if (ptr != p) {
            delete ptr;
            ptr = p;
        }
    }

    T* get() const {
        return ptr;
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    
    UniquePtr<int> number(new int(10));

    cout << "Initial value: " << *number.get() << endl;

    number.reset(new int(25));

    cout << "After reset: " << *number.get() << endl;

    number.reset(nullptr);

    if (number.get() == nullptr) {
        cout << "Память освобождена" << endl;
    }

    return 0;
}