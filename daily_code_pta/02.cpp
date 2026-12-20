#include <iostream>
#include <cstdio>
using namespace std;

class Stack {
private:
    struct Node {
        char data;
        Node* next;
        Node(char val) : data(val), next(nullptr) {}
    };
    Node* topNode;
public:
    Stack():topNode(nullptr){}

    void push(char val) {
        Node* newNode = new Node(val);
        newNode->next = topNode;
        topNode = newNode;
    }
    char pop(){
        char c = topNode->data;
        Node* temp = topNode;
        topNode = topNode->next;
        delete temp;
        return c;
    }
    char getTop(){
        return topNode->data;
    }
    bool isEmpty(){
        return topNode == nullptr;
    }
    ~Stack() {
        while (!isEmpty()) {
            Node* temp = topNode;
            topNode = topNode->next;
            delete temp;
        }
    }
};

int getPriority(char ch)
{
    if(ch == '{') return 4;
    if(ch == '[') return 3;
    if(ch == '(') return 2;
    if(ch == '<') return 1;
    return 0;
}

bool Pair(char left, char right)
{
    if(left == '{' && right == '}') return true;
    if(left == '[' && right == ']') return true;
    if(left == '(' && right == ')') return true;
    if(left == '<' && right == '>') return true;
    return false;
}

int main() {
    int n;
    cin >> n;
    cin.ignore();

    for(int i = 0; i < n; i++)
    {
        Stack stack;
        char str[1001];
        int m = 0;
        char temp;
        while(scanf("%c", &temp) == 1)
        {
            if(temp == '\n') break;
            if(temp=='{'||temp=='}'||temp=='['||temp==']'||temp=='('||temp==')'||temp=='<'||temp=='>')
            {
                if(m < 1000)
                {
                    str[m] = temp;
                    m++;
                }
            }
        }
        str[m] = '\0';

        bool suc = true;
        for(int i = 0; str[i] != '\0'; i++)
        {
            char c = str[i];
            if(c == '{' || c == '[' || c == '(' || c == '<')
            {
                if(!stack.isEmpty())
                {
                    char top = stack.getTop();
                    if(getPriority(c) > getPriority(top)-1)
                    {
                        suc = false;
                        break;
                    }
                }
                stack.push(c);
            }
            else
            {
                if(stack.isEmpty()){ suc = false; break; }
                char topCh = stack.getTop();
                if(!Pair(topCh, c))
                {
                    suc = false;
                    break;
                }
                stack.pop();
            }
        }
        if(suc && !stack.isEmpty()) suc = false;

        if(suc) cout << "Match" << endl;
        else cout << "Fail" << endl;
    }
    return 0;
}
