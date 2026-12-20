#include<iostream>
class A {
    int i;
    int* p;  // 指针成员 → 必须深拷贝

public:
    // 构造函数：给指针分配内存
    A(int n) : i(n) {
        p = new int(100);  // 堆上分配内存，p指向它
    };

    A() {
        i = 0;
        p = new int(0);   // 无参构造也要分配内存
    };

    int num() {
        return i;
    };

    // ======================
    // 深拷贝：赋值运算符重载
    // ======================
    A& operator=(const A& other) {
        std::cout << "      → A::operator= 被调用\n";
        if (this != &other) {
            // 1. 拷贝普通变量
            i = other.i;

            // 2. 深拷贝核心：先释放自己的旧内存，再分配新内存
            delete p;            // 释放当前对象的旧堆内存
            p = new int(*other.p); // 新建一块内存，拷贝值 → 这就是深拷贝
        }
        return *this;
    }

    // 虚析构函数：释放指针p指向的堆内存
    virtual ~A() {
        delete p;  // 深拷贝必须释放内存！
        std::cout << "该A已销毁\n";
    };
};

class B : virtual public A {
    int j;
public:
    int num() { return j; }
    B() : j(0), A(0) {}  // 添加默认构造
    B(int n, int m) : j(n), A(m) {};

    // 派生类赋值运算符
    B& operator=(const B& other) {
        std::cout << "    → B::operator= 被调用\n";
        A::operator=(other);  // 调用基类深拷贝
        if (this != &other) {
            j = other.j;
        }
        return *this;
    }

    virtual ~B() {
        std::cout << "该B已销毁\n";
    };
};

class C : virtual public A {
    int j;
public:
    int num() { return j; }
    C(int n, int m) : j(n), A(m) {};

    // 派生类赋值运算符
    C& operator=(const C& other) {
        std::cout << "    → C::operator= 被调用\n";
        A::operator=(other);  // 调用基类深拷贝
        if (this != &other) {
            j = other.j;
        }
        return *this;
    }

    virtual ~C() {
        std::cout << "该C已销毁\n";
    };
};
class D : public C, public B {
    int j;
public:
    int num() { return j; }
    D(int n, int m,int v) : j(n), B(15,m),C(16,v) {};

    // 派生类赋值运算符
    D& operator=(const D& other) {
        C::operator=(other);  // 通过 C 路径赋值 A
        if (this != &other) {
            j = other.j;
        }
        return *this;
    }

    virtual ~D() {
        std::cout << "该D已销毁\n";
    };
};
int main() {
    A* a = new A(0);
    B* b = new B(10, 13);
    C* c = new C(12, 14);
    D* d = new D(1,2,3);

    std::cout << "=== 原始值 ===\n";
    std::cout << "b->num(): " << b->num() << "\n";  // B 的 j
    std::cout << "d->num(): " << d->num() << "\n";  // D 的 j

    std::cout << "\n=== 用 D 赋值给 B ===\n";
    B* b2 = new B();
    std::cout << "赋值前：b2->A::num(): " << b2->A::num() << " (B 中的 A)\n";
    std::cout << "赋值前：*d 中的 A 值: " << static_cast<B*>(d)->A::num() << " (B路径) 或 " << static_cast<C*>(d)->A::num() << " (C路径)\n";
    std::cout << "执行 *b2 = *d:\n";
    *b2 = *d;  // D 对象赋值给 B
    std::cout << "赋值后：b2->A::num(): " << b2->A::num() << "\n";
    std::cout << "赋值后：b2->num(): " << b2->num() << "\n";

    delete a;
    delete b;
    delete c;
    delete d;
    delete b2;

    return 0;
}