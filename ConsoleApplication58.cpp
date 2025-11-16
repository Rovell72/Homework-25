//#include <iostream>
//using namespace std;
//
//template <typename T>
//class UniquePtr {
//    T* ptr;
//public:
//    UniquePtr(T* p = nullptr) : ptr(p) {}
//
//    ~UniquePtr() {
//        delete ptr;
//    }
//
//    UniquePtr(const UniquePtr&) = delete;
//    UniquePtr& operator=(const UniquePtr&) = delete;
//
//    UniquePtr(UniquePtr&& other) {
//        ptr = other.ptr;
//        other.ptr = nullptr;
//    }
//
//    UniquePtr& operator=(UniquePtr&& other) {
//        if (this != &other) {
//            delete ptr;
//            ptr = other.ptr;
//            other.ptr = nullptr;
//        }
//        return *this;
//    }
//
//    T& operator*() { return *ptr; }
//    T* operator->() { return ptr; }
//    T* get() const { return ptr; }
//
//    void reset(T* p = nullptr) {
//        delete ptr;
//        ptr = p;
//    }
//};
//
//template <typename T>
//class SharedPtr {
//    T* ptr;
//    int* count;
//
//public:
//    SharedPtr(T* p = nullptr) {
//        ptr = p;
//        if (p) count = new int(1);
//        else count = nullptr;
//    }
//
//    ~SharedPtr() {
//        release();
//    }
//
//    SharedPtr(const SharedPtr& other) {
//        ptr = other.ptr;
//        count = other.count;
//        if (count) (*count)++;
//    }
//
//    SharedPtr& operator=(const SharedPtr& other) {
//        if (this != &other) {
//            release();
//            ptr = other.ptr;
//            count = other.count;
//            if (count) (*count)++;
//        }
//        return *this;
//    }
//
//    SharedPtr(SharedPtr&& other) {
//        ptr = other.ptr;
//        count = other.count;
//        other.ptr = nullptr;
//        other.count = nullptr;
//    }
//
//    SharedPtr& operator=(SharedPtr&& other) {
//        if (this != &other) {
//            release();
//            ptr = other.ptr;
//            count = other.count;
//            other.ptr = nullptr;
//            other.count = nullptr;
//        }
//        return *this;
//    }
//
//    void release() {
//        if (count) {
//            (*count)--;
//            if (*count == 0) {
//                delete ptr;
//                delete count;
//            }
//        }
//    }
//
//    int use_count() const {
//        return count ? *count : 0;
//    }
//
//    T& operator*() { return *ptr; }
//    T* operator->() { return ptr; }
//
//    void reset(T* p = nullptr) {
//        release();
//        ptr = p;
//        count = (p ? new int(1) : nullptr);
//    }
//
//    T* get() const { return ptr; }
//};
//struct Test {
//    int x;
//    Test(int v) : x(v) { cout << "Test(" << x << ") constructed\n"; }
//    ~Test() { cout << "Test(" << x << ") destroyed\n"; }
//    void show() { cout << "Value = " << x << endl; }
//};
//int main() {
//    cout << "=== UniquePtr test ===\n";
//    {
//        UniquePtr<Test> u1(new Test(10));
//        u1->show();
//
//        UniquePtr<Test> u2 = std::move(u1);
//        if (!u1.get()) cout << "u1 is empty\n";
//
//        u2->show();
//    }
//    cout << "\nSharedPtr test\n";
//    {
//        SharedPtr<Test> s1(new Test(20));
//        cout << "count = " << s1.use_count() << endl;
//
//        {
//            SharedPtr<Test> s2 = s1;
//            cout << "count = " << s1.use_count() << endl;
//            s2->show();
//        }
//        cout << "after block count = " << s1.use_count() << endl;
//        SharedPtr<Test> s3(new Test(30));
//        s3 = s1;
//        cout << "count = " << s1.use_count() << endl;
//    }
//    return 0;
//}
