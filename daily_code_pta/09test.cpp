#include <iostream>
#include <queue>
#include <string>
#include <vector>
using namespace std;

struct hfnode{
    int weight;
    char ch;
    int min;
    struct hfnode* lch,*rch;

    hfnode(int c,int w):ch(c),min(c),weight(w),lch(NULL),rch(NULL){}
    hfnode(hfnode* left,hfnode* right):ch(0),weight(left->weight + right->weight),
    min(left->ch>right->ch?right->ch:left->ch),lch(left),rch(right){}
};

struct cmp{
    bool operator()(hfnode* x,hfnode* y){
        if(x->weight!=y->weight){
            return x->weight > y->weight;
        }
        else{
            return x->min > y->min;
        }
    }
};
string code[256];
void dfs(hfnode* root,string path){
    if(!root->lch&&!root->rch){
        code[(char)root->ch] = path;
        return;
    }
    if(root->lch)
        dfs(root->lch,path + '0');
    if(root->rch)
        dfs(root->rch,path + '1');
};
string decode(hfnode* root,const string& str){
    string result;
    hfnode* cur = root;
    for(char ch:str){
        if(ch==0){
            cur= cur->lch;
        }
        else{
            cur = cur->rch;
        }
        if(!cur->lch&&!cur->rch){
            result +=cur->ch;
            cur = root;
        }
    }
    return result;
}
void freenode(hfnode* root){
    
    freenode(root->lch);
    freenode(root->rch);
    delete root;
}