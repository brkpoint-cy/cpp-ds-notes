#include "Polynomial.h"

int main() {
    std::cout << "========== 多项式类测试 ==========\n\n";

    // 1. 创建多项式
    std::cout << "--- 1. 创建并输出多项式 ---\n";
    Polynomial p1({5, 0, 0, -6, -1});  // -x^4 - 6x^3 + 5
    Polynomial p2({1, 1});             // x + 1
    Polynomial p3({0, 0, 3});          // 3x^2
    Polynomial p4({-5});               // -5
    Polynomial p5({0, 0, 0});          // 0 (零多项式)
    Polynomial p6;                     // 默认构造: 0

    std::cout << "p1 = "; p1.print(); std::cout << "\n";
    std::cout << "p2 = "; p2.print(); std::cout << "\n";
    std::cout << "p3 = "; p3.print(); std::cout << "\n";
    std::cout << "p4 = "; p4.print(); std::cout << "\n";
    std::cout << "p5 = "; p5.print(); std::cout << "\n";
    std::cout << "p6 = "; p6.print(); std::cout << "\n";

    // 2. 静态成员计数
    std::cout << "\n--- 2. 当前多项式数量 ---\n";
    std::cout << "Polynomial::getCount() = " << Polynomial::getCount() << "\n";

    // 3. 拷贝构造函数
    std::cout << "\n--- 3. 拷贝构造函数 ---\n";
    Polynomial p7(p1);
    std::cout << "p7 (p1的拷贝) = "; p7.print(); std::cout << "\n";

    // 4. 计算多项式的值
    std::cout << "\n--- 4. 计算多项式的值 ---\n";
    std::cout << "p1(2) = " << p1.evaluate(2) << "\n";
    std::cout << "p2(3) = " << p2.evaluate(3) << "\n";
    std::cout << "p3(4) = " << p3.evaluate(4) << "\n";

    // 5. 加法
    std::cout << "\n--- 5. 多项式加法 ---\n";
    Polynomial sum1 = p1 + p2;
    std::cout << "p1 + p2 = "; sum1.print(); std::cout << "\n";

    Polynomial sum2 = p1 + p3;
    std::cout << "p1 + p3 = "; sum2.print(); std::cout << "\n";

    Polynomial sum3 = p2 + p4;
    std::cout << "p2 + p4 = "; sum3.print(); std::cout << "\n";

    // 6. 减法
    std::cout << "\n--- 6. 多项式减法 ---\n";
    Polynomial diff1 = p1 - p2;
    std::cout << "p1 - p2 = "; diff1.print(); std::cout << "\n";

    Polynomial diff2 = p2 - p1;
    std::cout << "p2 - p1 = "; diff2.print(); std::cout << "\n";

    // 7. 乘法
    std::cout << "\n--- 7. 多项式乘法 ---\n";
    Polynomial prod1 = p1 * p2;
    std::cout << "p1 * p2 = "; prod1.print(); std::cout << "\n";

    Polynomial prod2 = p3 * p4;
    std::cout << "p3 * p4 = "; prod2.print(); std::cout << "\n";

    Polynomial prod3 = p5 * p1;  // 零多项式相乘
    std::cout << "p5 * p1 = "; prod3.print(); std::cout << "\n";

    // 8. 赋值运算
    std::cout << "\n--- 8. 赋值运算 ---\n";
    Polynomial p8;
    p8 = p1;
    std::cout << "p8 (p1赋值) = "; p8.print(); std::cout << "\n";

    // 自赋值
    p8 = p8;
    std::cout << "p8 自赋值后 = "; p8.print(); std::cout << "\n";

    // 链式赋值
    Polynomial p9, p10;
    p9 = p10 = p1;
    std::cout << "p9 (链式赋值) = "; p9.print(); std::cout << "\n";
    std::cout << "p10 (链式赋值) = "; p10.print(); std::cout << "\n";

    // 9. 混合运算
    std::cout << "\n--- 9. 混合运算 (p1+p2)*p3 - p1 ---\n";
    Polynomial complex = (p1 + p2) * p3 - p1;
    std::cout << "结果 = "; complex.print(); std::cout << "\n";

    // 10. const 正确性测试
    std::cout << "\n--- 10. const对象调用const成员函数 ---\n";
    const Polynomial cp({1, 2, 3});  // 3x^2 + 2x + 1
    std::cout << "cp = "; cp.print(); std::cout << "\n";
    std::cout << "cp.degree = " << cp.getDegree() << "\n";
    std::cout << "cp(5) = " << cp.evaluate(5) << "\n";

    // 最后统计
    std::cout << "\n--- 最终多项式数量 ---\n";
    std::cout << "Polynomial::getCount() = " << Polynomial::getCount() << "\n";

    return 0;
}
