#include <iostream>
using namespace std;

template <typename T>
class UniquePtr {
private:
    T* ptr;

public:
    // Конструктор
    explicit UniquePtr(T* p = nullptr) : ptr(p) {}

    // Забороняємо копіювання
    UniquePtr(const UniquePtr&) = delete;
    UniquePtr& operator=(const UniquePtr&) = delete;

    // Дозволяємо переміщення
    UniquePtr(UniquePtr&& other) {
        ptr = other.ptr;
        other.ptr = nullptr;
    }

    UniquePtr& operator=(UniquePtr&& other) {
        if (this != &other) {
            delete ptr;
            ptr = other.ptr;
            other.ptr = nullptr;
        }
        return *this;
    }

    // Деструктор
    ~UniquePtr() {
        delete ptr;
    }

    T* get() const { return ptr; }

    T& operator*() { return *ptr; }
    T* operator->() { return ptr; }
};

template <typename T>
class SharedPtr {
private:
    T* ptr;
    int* count;

public:
    // Конструктор
    explicit SharedPtr(T* p = nullptr) : ptr(p) {
        if (p) count = new int(1);
        else count = nullptr;
    }

    // Копіювання
    SharedPtr(const SharedPtr& other) {
        ptr = other.ptr;
        count = other.count;
        if (count) (*count)++;
    }

    // Оператор присвоєння
    SharedPtr& operator=(const SharedPtr& other) {
        if (this != &other) {
            release();

            ptr = other.ptr;
            count = other.count;
            if (count) (*count)++;
        }
        return *this;
    }

    // Деструктор
    ~SharedPtr() {
        release();
    }

    void release() {
        if (count) {
            (*count)--;
            if (*count == 0) {
                delete ptr;
                delete count;
            }
        }
    }

    int use_count() const {
        return count ? *count : 0;
    }

    T& operator*() { return *ptr; }
    T* operator->() { return ptr; }
};

class Test {
public:
    int value;

    Test(int v) : value(v) {
        cout << "Created: " << value << endl;
    }

    ~Test() {
        cout << "Deleted: " << value << endl;
    }
};

int main() {

    cout << "=== UniquePtr Test ===" << endl;

    UniquePtr<Test> up1(new Test(10));
    cout << up1->value << endl;

    UniquePtr<Test> up3 = move(up1); 

    cout << "\n=== SharedPtr Test ===" << endl;

    SharedPtr<Test> sp1(new Test(20));

    {
        SharedPtr<Test> sp2 = sp1;
        cout << "Count: " << sp1.use_count() << endl;

        {
            SharedPtr<Test> sp3 = sp2;
            cout << "Count: " << sp1.use_count() << endl;
        }

        cout << "Count after sp3 destroyed: " << sp1.use_count() << endl;
    }

    cout << "Count after sp2 destroyed: " << sp1.use_count() << endl;

    return 0;
}