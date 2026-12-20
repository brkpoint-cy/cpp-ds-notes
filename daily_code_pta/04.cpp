#include <iostream>
#include <vector>
#include <string>
using namespace std;

// 运算符编码为负数，操作数为非负数，天然区分
const long long OP_ADD = -1, OP_SUB = -2, OP_MUL = -3, OP_DIV = -4, OP_POW = -5;

long long ipow(long long base, long long exp) {
    if (base == 1) return 1;
    if (base == -1) return (exp & 1) ? -1 : 1;
    long long r = 1;
    while (exp > 0) {
        if (exp & 1) r *= base;
        exp >>= 1;
        if (exp) base *= base;
    }
    return r;
}

int prec(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    return 1;
}

long long opCode(char c) {
    switch (c) {
        case '+': return OP_ADD;
        case '-': return OP_SUB;
        case '*': return OP_MUL;
        case '/': return OP_DIV;
    }
    return OP_POW;
}

// 中缀转后缀，结果直接存成数字/编码序列
void toPostfix(const string& s, vector<long long>& post) {
    post.clear();
    vector<char> op;
    for (size_t i = 0; i < s.size(); i++) {
        char c = s[i];
        if (c == ' ' || c == '\r' || c == '\t') continue;
        if (c >= '0' && c <= '9') {
            long long v = 0;
            while (i < s.size() && s[i] >= '0' && s[i] <= '9')
                v = v * 10 + (s[i++] - '0');
            i--;
            post.push_back(v);
        } else if (c == '(') {
            op.push_back(c);
        } else if (c == ')') {
            while (op.back() != '(') { post.push_back(opCode(op.back())); op.pop_back(); }
            op.pop_back();
        } else {
            int p = prec(c);
            while (!op.empty() && op.back() != '(' && prec(op.back()) >= p) {
                post.push_back(opCode(op.back()));
                op.pop_back();
            }
            op.push_back(c);
        }
    }
    while (!op.empty()) { post.push_back(opCode(op.back())); op.pop_back(); }
}

// 后缀求值，除零返回 false
bool evalPostfix(const vector<long long>& post, long long& result) {
    vector<long long> num;
    for (long long t : post) {
        if (t >= 0) { num.push_back(t); continue; }
        long long b = num.back(); num.pop_back();
        long long a = num.back(); num.pop_back();
        switch (t) {
            case OP_ADD: num.push_back(a + b); break;
            case OP_SUB: num.push_back(a - b); break;
            case OP_MUL: num.push_back(a * b); break;
            case OP_DIV:
                if (b == 0) return false;
                num.push_back(a / b);
                break;
            case OP_POW: num.push_back(ipow(a, b)); break;
        }
    }
    result = num.back();
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    vector<long long> post;
    post.reserve(1024);
    while (getline(cin, s)) {
        if (s.empty() || s == "\r") continue;
        toPostfix(s, post);
        long long ans;
        if (evalPostfix(post, ans)) cout << ans << '\n';
        else cout << "INVALID\n";
    }
    return 0;
}