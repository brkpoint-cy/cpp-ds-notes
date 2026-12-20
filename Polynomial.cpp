#include "Polynomial.h"
#include <algorithm>

int Polynomial::count = 0;

// 私有辅助函数：去除尾部的零系数，保持 degree 为最高非零项的指数
void Polynomial::trim() {
    while (degree > 0 && coeffs[degree] == 0.0) {
        --degree;
    }
}

// 构造函数 / 析构函数
// 默认构造：构造零多项式，分配长度为1的系数数组并初始化为0，degree=0
Polynomial::Polynomial() : coeffs(new double[1]{0.0}), degree(0) {
    ++count;
}

// 从系数向量构造：向量长度为 n 则分配 n 个系数，向量下标 i 对应 x^i
Polynomial::Polynomial(const std::vector<double>& c)
    : coeffs(new double[c.size()]), degree(static_cast<int>(c.size()) - 1) {
    for (size_t i = 0; i < c.size(); ++i) {
        coeffs[i] = c[i];
    }
    trim();
    ++count;
}

// 拷贝构造：进行深拷贝，分配新的数组并复制每个系数
Polynomial::Polynomial(const Polynomial& other)
    : coeffs(new double[other.degree + 1]), degree(other.degree) {
    for (int i = 0; i <= degree; ++i) {
        coeffs[i] = other.coeffs[i];
    }
    ++count;
}

// 析构：释放动态数组并更新对象计数
Polynomial::~Polynomial() {
    delete[] coeffs;
    --count;
}

// 静态成员：返回当前存在的 Polynomial 对象数
int Polynomial::getCount() {
    return count;
}

int Polynomial::getDegree() const {
    return degree;
}

// 成员函数：打印多项式
void Polynomial::print() const {
    // 零多项式特殊处理
    if (degree == 0 && coeffs[0] == 0.0) {
        std::cout << "0";
        return;
    }

    bool first = true;
    for (int i = degree; i >= 0; --i) {
        double c = coeffs[i];
        if (c == 0.0) continue;

        // 符号处理：首项单独处理以避免前导 +
        if (first) {
            if (c < 0) std::cout << "-";
            first = false;
        } else {
            std::cout << (c > 0 ? "+" : "-");
        }

        // 系数的绝对值和 x 部分的输出规则
        double abs_c = (c > 0 ? c : -c);
        if (i == 0) {
            std::cout << abs_c;
        } else {
            if (abs_c != 1.0) std::cout << abs_c; // 系数为 ±1 时省略数字
            std::cout << "x";
            if (i > 1) std::cout << "^" << i;
        }
    }
}

// 在 x 处求值：使用霍纳法（Horner）以减少运算量和数值误差
double Polynomial::evaluate(double x) const {
    double result = coeffs[degree];
    for (int i = degree - 1; i >= 0; --i) {
        result = result * x + coeffs[i];
    }
    return result;
}

// 赋值运算符：先释放原有内存，再分配并深拷贝
Polynomial& Polynomial::operator=(const Polynomial& other) {
    if (this == &other) return *this;

    delete[] coeffs;

    degree = other.degree;
    coeffs = new double[degree + 1];
    for (int i = 0; i <= degree; ++i) {
        coeffs[i] = other.coeffs[i];
    }

    return *this;
}

// 友元算术运算：先在临时动态数组中计算系数，再构造成 vector 传入构造函数，最后释放临时内存
Polynomial operator+(const Polynomial& a, const Polynomial& b) {
    int maxDeg = std::max(a.degree, b.degree);
    double* tmp = new double[maxDeg + 1]();

    for (int i = 0; i <= a.degree; ++i) tmp[i] += a.coeffs[i];
    for (int i = 0; i <= b.degree; ++i) tmp[i] += b.coeffs[i];

    std::vector<double> vec(tmp, tmp + maxDeg + 1);
    delete[] tmp;

    return Polynomial(vec);
}

Polynomial operator-(const Polynomial& a, const Polynomial& b) {
    int maxDeg = std::max(a.degree, b.degree);
    double* tmp = new double[maxDeg + 1]();

    for (int i = 0; i <= a.degree; ++i) tmp[i] += a.coeffs[i];
    for (int i = 0; i <= b.degree; ++i) tmp[i] -= b.coeffs[i];

    std::vector<double> vec(tmp, tmp + maxDeg + 1);
    delete[] tmp;

    return Polynomial(vec);
}

Polynomial operator*(const Polynomial& a, const Polynomial& b) {
    int newDeg = a.degree + b.degree;
    double* tmp = new double[newDeg + 1]();

    for (int i = 0; i <= a.degree; ++i) {
        for (int j = 0; j <= b.degree; ++j) {
            tmp[i + j] += a.coeffs[i] * b.coeffs[j];
        }
    }

    std::vector<double> vec(tmp, tmp + newDeg + 1);
    delete[] tmp;

    return Polynomial(vec);
}
