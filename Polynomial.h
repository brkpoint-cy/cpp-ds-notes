#ifndef POLYNOMIAL_H
#define POLYNOMIAL_H

#include <iostream>
#include <vector>

class Polynomial {
private:
    double* coeffs;  // 指向系数的动态数组，coeffs[i] 表示 x^i 项的系数
    int degree;       // 多项式的实际次数（最高非零项的指数）
    static int count; // 当前存在的 Polynomial 对象数量（用于统计）

    void trim();  // 去除尾部的零系数并更新 degree（保持表示最简）

public:
    Polynomial();                            // 默认构造：构造零多项式，分配长度为1的系数数组，degree=0
    Polynomial(const std::vector<double>& c); // 从系数向量构造：向量下标 i 对应 x^i 的系数
    Polynomial(const Polynomial& other);     // 拷贝构造：深拷贝系数数组，保持独立内存
    ~Polynomial();                           // 析构：释放动态分配的系数数组，维护 count

    static int getCount();  // 返回当前存在的 Polynomial 对象数量

    void print() const;                      // 以可读形式打印多项式（例如：-3x^2+2x+1）
    double evaluate(double x) const;         // 在给定 x 值处计算多项式的值（霍纳法）
    int getDegree() const;                   // 返回多项式的次数（degree）

    Polynomial& operator=(const Polynomial& other);  // 赋值运算：深拷贝系数数组

    // 友元函数：算术运算符（返回新的 Polynomial 对象）
    friend Polynomial operator+(const Polynomial& a, const Polynomial& b);
    friend Polynomial operator-(const Polynomial& a, const Polynomial& b);
    friend Polynomial operator*(const Polynomial& a, const Polynomial& b);
};

#endif
