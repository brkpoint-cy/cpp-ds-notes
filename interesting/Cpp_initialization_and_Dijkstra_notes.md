# C++ 初始化与 Dijkstra 笔记

本文整理了之前关于 Dijkstra、`pair`、类型别名、初始化语法、继承转换和 C/C++ 区别的讨论。

---

## 1. Dijkstra 中常见的工业写法

工业代码通常使用邻接表、优先队列、过期队列节点检查和前驱数组。

```cpp
#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>
#include <utility>

using namespace std;

using LL = long long;
using Edge = pair<int, LL>;

class Dijkstra {
public:
    explicit Dijkstra(int n) : graph(n), parent(n, -1) {}

    void addDirectedEdge(int u, int v, LL weight) {
        graph[u].push_back({v, weight});
    }

    void addUndirectedEdge(int u, int v, LL weight) {
        addDirectedEdge(u, v, weight);
        addDirectedEdge(v, u, weight);
    }

    vector<LL> run(int start) {
        const LL inf = numeric_limits<LL>::max();
        vector<LL> dist(graph.size(), inf);

        using QueueItem = pair<LL, int>;
        priority_queue<
            QueueItem,
            vector<QueueItem>,
            greater<QueueItem>
        > pq;

        fill(parent.begin(), parent.end(), -1);
        dist[start] = 0;
        pq.push({0, start});

        while (!pq.empty()) {
            auto [currentDist, u] = pq.top();
            pq.pop();

            // 忽略已经过期的队列记录
            if (currentDist != dist[u]) {
                continue;
            }

            for (const auto& [v, weight] : graph[u]) {
                if (weight < 0) {
                    continue;
                }

                LL newDist = currentDist + weight;

                if (newDist < dist[v]) {
                    dist[v] = newDist;
                    parent[v] = u;
                    pq.push({newDist, v});
                }
            }
        }

        return dist;
    }

    vector<int> getPath(int start, int end) const {
        vector<int> path;

        if (parent[end] == -1 && start != end) {
            return path;
        }

        for (int v = end; v != -1; v = parent[v]) {
            path.push_back(v);
            if (v == start) {
                break;
            }
        }

        reverse(path.begin(), path.end());
        return path;
    }

private:
    vector<vector<Edge>> graph;
    vector<int> parent;
};
```

上面的示例中，松弛成功时应把更新后的节点编号压入队列：

```cpp
pq.push({newDist, v});
```

不能写成：

```cpp
pq.push({newDist, u});
```

因此完整实现需要保留该节点编号为 `v`。

### 工业写法重点

- 使用 `long long`，防止距离累加溢出。
- 使用 `numeric_limits<LL>::max()` 表示无穷大。
- 使用邻接表表示稀疏图。
- 使用优先队列保存待处理节点。
- 弹出队列元素时检查它是否仍然有效。
- 使用 `parent[v]` 保存前驱。
- Dijkstra 要求所有边权不能为负。
- 对起点、终点、编号范围和不可达情况进行处理。

如果可能发生加法溢出，还应使用安全的距离比较：

```cpp
if (weight < inf - currentDist) {
    LL newDist = currentDist + weight;
}
```

---

## 2. `std::pair`

`pair` 是标准库提供的二元类型：

```cpp
#include <utility>

std::pair<int, long long> edge;
```

也可以写成：

```cpp
std::pair<int, long long> edge;
```

实际上没有内置的 `std::long long`；通常直接使用：

```cpp
std::pair<int, long long> edge;
```

创建对象：

```cpp
std::pair<int, long long> edge{2, 10LL};
```

等价的两参数构造：

```cpp
std::pair<int, long long> edge(2, 10LL);
```

访问成员：

```cpp
edge.first;
edge.second;
```

例如：

```cpp
std::pair<int, long long> edge{2, 10LL};

int destination = edge.first;
long long weight = edge.second;
```

`std::pair` 没有下标运算符：

```cpp
edge[0]; // 错误
edge[1]; // 错误
```

---

## 3. `using`

### 引入整个命名空间

```cpp
using namespace std;
```

表示允许直接使用 `std` 中的名称：

```cpp
vector<int> v;
```

等价于：

```cpp
std::vector<int> v;
```

不建议在大型头文件中使用 `using namespace std;`，可能产生名称冲突。

### 类型别名

```cpp
using LL = long long;
using Edge = pair<int, LL>;
```

表示：

```cpp
LL                 = long long
Edge               = pair<int, long long>
```

类型别名不会创建新类型，只是给已有类型起新名字。

### 局部类型别名

类型别名可以放在函数中：

```cpp
using QueueItem = pair<LL, int>;
```

它只在所在作用域有效。

优先队列元素的含义可以是：

```cpp
QueueItem = pair<当前距离, 节点编号>
```

例如：

```cpp
priority_queue<
    QueueItem,
    vector<QueueItem>,
    greater<QueueItem>
> pq;
```

`priority_queue` 不会自动创建名为 `QueueItem` 的类型。只有显式写过：

```cpp
using QueueItem = pair<LL, int>;
```

之后才可以使用 `QueueItem`。

不写别名时可以这样写：

```cpp
priority_queue<
    pair<LL, int>,
    vector<pair<LL, int>>,
    greater<pair<LL, int>>
> pq;

pq.push({newDist, v});
```

---

## 4. `auto`

`auto` 让编译器根据右侧表达式推导变量类型。

```cpp
auto edge = pq.top();
```

编译器可能推导出：

```cpp
pair<long long, int> edge = pq.top();
```

更明确的写法是：

```cpp
QueueItem edge = pq.top();
```

`auto` 适合类型很长或由表达式确定的场景：

```cpp
auto iterator = graph[u].begin();

for (const auto& edge : graph[u]) {
}
```

需要注意：

```cpp
auto x = 1;
```

这里 `x` 是 `int`，不是 `long long`。

常量和引用不会自动保留除非写出来：

```cpp
auto item = edge;           // 副本
const auto& item = edge;    // 常量引用
auto& item = edge;          // 引用
```

---

## 5. 结构化绑定

结构化绑定用于把对象中的元素拆开：

```cpp
std::pair<int, long long> edge{2, 10LL};
auto [destination, weight] = edge;
```

结果相当于：

```cpp
int destination = edge.first;
long long weight = edge.second;
```

方括号在这里不是下标访问，而是结构化绑定语法。

在范围循环中：

```cpp
for (const auto& [destination, weight] : graph[u]) {
}
```

- `destination` 是邻接点编号
- `weight` 是边权
- 结果只读或只引用取决于声明

另一个结构化绑定例子：

```cpp
std::tuple<int, double, std::string> value{1, 2.5, "ok"};
auto [a, b, c] = value;
```

---

## 6. 花括号 `{}` 与初始化

花括号本身不是固定的列表、元组或集合语法。目标类型决定花括号如何初始化对象。

例如：

```cpp
int x{10};
pair<int, long long> edge{2, 10LL};
vector<int> values{1, 2, 3};
array<int, 3> arr{1, 2, 3};
```

分别对应：

- 基本类型直接初始化
- `pair` 普通构造函数初始化
- `vector` 初始化列表重载
- `array` 聚合初始化

花括号初始化具有统一的语法，但没有统一的数据结构语义。

---

## 7. 成员初始化列表

构造函数冒号后面的初始化列表称为成员初始化列表：

```cpp
class Student {
    int age;

public:
    Student(int ageValue) : age(ageValue) {
    }
};
```

其中：

```cpp
age(ageValue)
```

是在进入构造函数函数体之前初始化成员 `age`。

也可以写赋值：

```cpp
Student(int ageValue) {
    age = ageValue;
}
```

但二者不是完全等价：

- 初始化列表是真正的成员初始化。
- 函数体赋值先初始化成员，再进行赋值。
- 常量成员和引用成员通常只能使用初始化列表。
- 没有默认构造函数的成员通常需要使用初始化列表。

派生类初始化基类子对象时仍然使用成员初始化列表：

```cpp
class Base {
public:
    Base(int value) {}
};

class Derived : public Base {
public:
    Derived() : Base(10) {}
};
```

成员初始化列表和：

```cpp
Edge edge{2, 10LL};
```

是两个不同概念。前者属于构造函数语法，后者属于对象花括号初始化语法。

---

## 8. 花括号直接初始化与复制列表初始化

### 直接列表初始化

```cpp
Edge edge{2, 10LL};
```

编译器明确知道左侧正在直接构造 `Edge`，可以考虑普通构造函数和 `explicit` 构造函数。

### 复制列表初始化

```cpp
Edge edge = {2, 10LL};
```

复制列表初始化要求右侧花括号能够进行允许隐式转换的初始化。

它不能考虑标记为 `explicit` 的构造函数。

例子：

```cpp
class Number {
public:
    explicit Number(int value) {}
};

Number a{10};        // 正确
Number b(10);        // 正确
Number c = {10};     // 错误
Number d = 10;       // 错误
```

普通工程代码中变量优先直接初始化：

```cpp
int count{10};
Edge edge{2, 10LL};
```

---

## 9. `explicit`

`explicit` 阻止构造函数用于隐式用户自定义转换。

```cpp
class Number {
public:
    explicit Number(int value) {}
};

void print(Number value) {}
```

下面不能隐式转换：

```cpp
print(10);
Number b = 10;
Number c = {10};
```

下面是显式构造：

```cpp
print(Number{10});
Number b{10};
Number c(10);
```

`explicit` 不表示构造函数不能调用，只表示不能被编译器隐式调用。

复制初始化和复制列表初始化也可能涉及复制或移动构造，但现代 C++ 中与纯右值的直接构造通常会应用强制复制省略，不会真正经历不必要的临时对象复制。

---

## 10. `std::initializer_list`

`std::initializer_list` 是接收花括号元素列表的只读参数视图。

例子：

```cpp
#include <initializer_list>

class Numbers {
public:
    Numbers(std::initializer_list<int> values) {
        for (int value : values) {
            // 只读遍历
        }
    }
};
```

调用：

```cpp
Numbers numbers{1, 2, 3, 4};
```

初始化列表参数是只读的：

```cpp
values.size();
values.begin();
values.end();
```

它不能保证你可以修改其中的元素，也不是一个动态数组。

如果需要保存元素，应复制到自有容器：

```cpp
class Numbers {
    vector<int> data;

public:
    Numbers(std::initializer_list<int> values)
        : data(values.begin(), values.end()) {
    }
};
```

`initializer_list` 不负责重载花括号。花括号是初始化语法，编译器通过重载决议决定调用普通构造函数、初始化列表构造函数、聚合初始化或其他初始化规则。

如果存在初始化列表构造函数：

```cpp
class Example {
public:
    Example(int a, int b);
    Example(std::initializer_list<int>);
};
```

那么：

```cpp
Example x{1, 2};
```

通常优先考虑：

```cpp
Example(std::initializer_list<int>)
```

而：

```cpp
Example x(1, 2);
```

直接考虑普通构造函数。

---

## 11. 圆括号构造和重载

圆括号构造主要是直接调用构造函数：

```cpp
class Example {
public:
    Example();
    Example(int value);
    Example(int first, int second);
};

Example a;
Example b(10);
Example c(10, 20);
```

这里不是重载圆括号本身，而是重载多个构造函数。

对象也可以重载函数调用运算符：

```cpp
class FunctionObject {
public:
    int operator()(int a, int b) const {
        return a + b;
    }
};

FunctionObject f;
int result = f(10, 20);
```

这调用的是：

```cpp
operator()(int, int)
```

---

## 12. 花括号与圆括号不总是等价

有普通构造函数：

```cpp
class Example {
public:
    Example(int a, int b) {}
};

Example a(1, 2);
Example b{1, 2};
```

通常都调用同一个构造函数。

但下面的形式可能不同：

```cpp
vector<int> a(10);
vector<int> b{10};
```

- `a(10)` 产生 10 个值为 0 的元素
- `b{10}` 产生一个值为 10 的元素

因为花括号优先考虑初始化列表重载。

基本类型的例子：

```cpp
int a(3.14); // a = 3
int b{3.14}; // 编译错误：禁止窄化转换
```

显式转换：

```cpp
int c = static_cast<int>(3.14);
```

---

## 13. C 与 C++ 的转换差异

C++ 中可以写：

```cpp
int a(3.14);
int b{3.14};
```

C 语言不能把圆括号作为变量直接初始化语法：

```c
int a(3.14); // 错误
```

C 语言通常写：

```c
int a = 3.14;
int b = (int)3.14;
```

浮点数转换为整数时，舍去小数部分，不是四舍五入：

```cpp
int a(3.14);  // 3
int b(-3.14); // -3
```

C++ 中使用花括号时会禁止该窄化转换：

```cpp
int a{3.14}; // 错误
```

主动转换：

```cpp
int a{static_cast<int>(3.14)};
```

---

## 14. 派生类、基类与自动转换

继承关系允许派生类隐式向上转型为基类：

```cpp
class Base {};
class Derived : public Base {};

Derived d;
Base* ptr = &d;
Base& ref = d;
```

这是继承提供的类型转换，不是构造函数转换。

反方向不能隐式转换：

```cpp
Base* base = &d;
Derived* derived = base; // 错误
```

需要安全或明确的显式转换：

```cpp
Derived* derived = dynamic_cast<Derived*>(base);
```

派生类对象复制给基类对象时会发生对象切片：

```cpp
Base base = d;
```

派生类额外成员不会保留在 `base` 中。因此通常优先传递基类引用或指针：

```cpp
void process(const Base& value);

Derived d;
process(d);
```

---

## 15. 构造函数转换与继承转换的区别

普通构造函数可以作为隐式转换入口：

```cpp
class Wrapper {
public:
    Wrapper(const Base& value) {}
};

Base base;
Wrapper wrapper = base;
```

如果构造函数标记为 `explicit`：

```cpp
class Wrapper {
public:
    explicit Wrapper(const Base& value) {}
};
```

复制初始化不能隐式调用：

```cpp
Wrapper wrapper = base; // 错误
```

需要显式构造：

```cpp
Wrapper wrapper{base};
Wrapper wrapper(base);
```

继承中的派生类到基类转换不受 `explicit` 构造函数限制：

```cpp
void process(const Base& value);

Derived d;
process(d); // 正确：派生类可隐式绑定到基类引用
```

---

## 16. 常用初始化写法

变量、`pair` 和自定义对象优先直接初始化：

```cpp
int count{10};
double ratio{1.5};

Edge edge{2, 10LL};
QueueItem item{100LL, 5};
```

当目标类型已经明确时，容器插入可以使用花括号：

```cpp
graph[u].push_back({v, weight});
pq.push({newDist, v});
```

当需要明确表达构造，也可以写：

```cpp
graph[u].push_back(Edge{v, weight});
graph[u].emplace_back(v, weight);
pq.push(QueueItem{newDist, v});
```

对于自定义对象，避免不必要的显式临时对象：

```cpp
Edge edge{2, 10LL};       // 推荐
Edge edge(2, 10LL);       // 也可以
Edge edge = {2, 10LL};    // 可以，但复制列表初始化语义更复杂
Edge edge = Edge{2, 10LL}; // 通常不必要
```

---

## 17. 最后需要记住的核心规律

1. 花括号是初始化语法，不是固定的数据结构。
2. 花括号最终由目标类型的构造函数、聚合规则或重载决议决定。
3. `initializer_list` 是接收多个花括号元素的只读参数视图。
4. 没有 `initializer_list` 构造函数时，普通构造函数仍然可以接收花括号参数。
5. `explicit` 阻止隐式使用构造函数或转换运算符。
6. 直接初始化允许考虑 `explicit`；复制初始化和复制列表初始化不允许。
7. 派生类到基类是语言规定的继承转换，不受 `explicit` 的影响。
8. 基本类型转换与用户定义转换遵循不同规则。
9. `pair` 没有下标访问，应使用 `first` 和 `second`，或使用结构化绑定。
10. 类型别名不会创建类型，只是给已有类型起新名字。
