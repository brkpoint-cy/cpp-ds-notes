#include<iostream>
#include<stack>
#include<string>

using namespace std;

int getpri(char c){
    if(c=='{'||c=='}') return 3;
    if(c=='['||c==']') return 2;
    if(c=='('||c==')') return 1;
    if(c=='<'||c=='>') return 0;
    return -1;
}
bool match(char a,char b){
    if(a=='{'&&b=='}') return true;
    if(a=='['&&b==']') return true;
    if(a=='('&&b==')') return true;
    if(a=='<'&&b=='>') return true;
    return false;
}


bool jud(const string& str){
    stack<char> st;
    for(auto it:str){
        if(it=='{'||it=='}'||it=='['||it==']'||
          it=='('||it==')'||it=='<'||it=='>') {
            if(it=='{'||it=='['||it=='('||it=='<'){
                if(!st.empty() &&getpri(it)>=getpri(st.top())){
                    return false;
                }
                st.push(char(it));
            }
            else{
                if(st.empty()) return false; 
                if(match(st.top(),it)){
                    st.pop();
                }else{
                    return false;
                }
            }
        } 
    }
    return (st.size()==0)?true:false;
} 

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    while(n--){
        string str;
        cin >> str;
        if(jud(str)){
            cout <<"Match"<<endl;
        }
        else{
            cout <<"Fail"<<endl;
        }
    }
    return 0;
}