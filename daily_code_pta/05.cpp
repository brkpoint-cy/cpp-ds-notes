#include<iostream>
#include<vector>
#include<string>
using namespace std;
class K{
    private:
    vector<char> st;
    string str;
    public:
    explicit K(const string& input)
        : st(input.size(), '\0'), str(input) {}
    void G(){
        vector<int> occurrences(256, 0);
        for(size_t i=0;i<str.size();++i){
            unsigned char ch=static_cast<unsigned char>(str[i]);
            st[i]=static_cast<char>('a'+occurrences[ch]);
            ++occurrences[ch];
        }
    }
    void FS(){
        G();
    }
    void print() const{
        for(char ch:st){
            cout<<ch;
        }
        cout<<'\n';
    }
};
int main(){
    string str1;
    if(!(cin>>str1)){
        return 0;
    }
    K m(str1);
    m.FS();
    m.print();
    return 0;
    
}