#include<iostream>
using namespace std;

class List {
public:
    struct Node {
        int val;
        Node *next;
        Node(int v) : val(v), next(nullptr) {}
    };
private:
    Node* dummy;
    int cnt = 0;
public:
    List() {
        dummy = new Node(-1);
    }
    ~List() {
        Node *cur = dummy;
        while (cur) {
            Node *del = cur;
            cur = cur->next;
            delete del;
        }
    }

    void push_back(int v) {
        Node *p = dummy;
        while (p->next) p = p->next;
        p->next = new Node(v);
        ++cnt;
    }

    void pop_back() {
        if (empty()) {
            cout << "invalid\n";
            return;
        }
        Node *p = dummy;
        while (p->next->next) {
            p = p->next;
        }
        Node *del = p->next;
        p->next = nullptr;
        delete del;
        --cnt;
    }

    int back() const {
        if (empty()) {
            cout << "invalid\n";
            return -1;
        }
        Node *p = dummy;
        while (p->next) {
            p = p->next;
        }
        return p->val;
    }

    bool empty() const {
        return cnt == 0;
    }

    size_t size() const {
        return static_cast<size_t>(cnt);
    }
};
