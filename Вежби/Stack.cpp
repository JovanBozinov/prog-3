#include <iostream>
#include <string>
#include <stack>
using namespace std;

class MinStack{
    pair<int, int> *arr;
    int size;
    void _cpy(const MinStack& orig){
        delete [] this->arr;
        this->arr = new pair<int, int>[orig.size];
        for(int i=0; i<orig.size; i++)
            this->arr[i]=orig.arr[i];
        this->size=orig.size;
    }
public:
    MinStack(const pair<int, int> *arr=nullptr, int size=0){
        this->size=size;
        this->arr=new pair<int, int>[size];
    }
    MinStack(const MinStack& orig){
        _cpy(orig);
    }
    ~MinStack(){
        delete [] arr;
    }
    MinStack& operator=(const MinStack orig){
        if(this!=&orig)
            _cpy(orig);
        return *this;
    }
    void push(int val){
        pair<int, int> *tmp = new pair<int, int>[this->size+1];
        for(int i=0; i<this->size; i++)
            tmp[i]=this->arr[i];
        tmp[size].first=val;
        if(size==0)
            tmp[size].second=val;
        else{
            if(tmp[size-1].second>val)
                tmp[size].second=val;
            else
                tmp[size].second=tmp[size-1].second;
        }
        delete [] this->arr;
        this->arr=tmp;
        size++;
    }
    int top(){
        if(size>0)
            return this->arr[size-1].first;
    }
    void pop(){
        if(size>0)
            size--;
    }
    int min(){
        if(size>0)
            return this->arr[size-1].second;
    }   
};

string removeDuplicates(string s){
    stack<char> st;
    for(int i=0; i<s.size(); i++){
        if(!st.empty() && st.top()==s[i])
            st.pop();
        else
            st.push(s[i]);
    }
    s.clear();
    while(!st.empty()){
        s.push_back(st.top());
        st.pop();
    }
    for(int i=0; i<s.size()/2; i++)
        swap(s[i], s[s.size()-i-1]);
    return s;
}
bool brackets(string s){
    stack<char> st;
    for(int i=0; i<s.size(); i++){
        if(!st.empty()){
            if(st.top()=='(' && s[i]==')')
                st.pop();
            else if(st.top()=='[' && s[i]==']')
                st.pop();
            else if(st.top()=='{' && s[i]=='}')
                st.pop();
            else
                st.push(s[i]);
        }
        else
            st.push(s[i]);
    }
    return st.empty()?true:false;
}
float postfix(string s){
    stack<float> st;
    for(int i=0; i<s.size(); i++){
        if('0'<=s[i] && s[i]<='9'){
            string tmp;
            int j=i;
            while(('0'<=s[j] && s[j]<='9') || s[j]=='.'){
                tmp+=s[j];
                j++;
            }
            st.push(stof(tmp));
            i=j;
        }
        else{
            if(s[i]=='+'){
                float a=st.top();
                st.pop();
                float b=st.top();
                st.pop();
                st.push(a+b);
            }
            if(s[i]=='-'){
                float a=st.top();
                st.pop();
                float b=st.top();
                st.pop();
                st.push(b-a);
            }
            if(s[i]=='*'){
                float a=st.top();
                st.pop();
                float b=st.top();
                st.pop();
                st.push(a*b);
            }
            if(s[i]=='/'){
                float a=st.top();
                st.pop();
                float b=st.top();
                st.pop();
                st.push(b/a);
            }
        }
    }
    return st.top();
}
struct TextEditor{
    string text;
    stack<pair<string, int>> undo;
    TextEditor(const string s): text(s){}
    void append(string s){
        text+=s;
        pair<string, int> tmp={s, 1};
        undo.push(tmp);
    }
    void remove(int k){
        string tmp=text;
        tmp.erase(0, tmp.size()-k);
        pair<string, int> temp={tmp, 2};
        undo.push(temp);
        text.erase(text.size()-k);
    }
    void print(int k){
        cout << text[k-1] << '\n';
    }
    void print(){
        cout << text << '\n';
    }
    void undo_last(){
        if(undo.empty())
            return;
        if(undo.top().second==1){
            text.erase(text.size()-undo.top().first.size());
            undo.pop();
        }
        else{
            text+=undo.top().first;
            undo.pop();
        }
    }
};

int main(){
    cout << removeDuplicates("cbbcda") << '\n';
    cout << brackets("([]{})") << '\n';
    cout << brackets("([)]") << '\n';
    MinStack st;
    st.push(3);
    st.push(6);
    st.push(2);
    st.push(5);
    st.push(7);
    cout << st.min() << '\n';
    st.pop();
    st.pop();
    st.pop();
    cout << st.min() << '\n';
    cout << postfix("4.2 4.8 + 3 /") << '\n';
    TextEditor text("abc");
    text.remove(1);
    text.print(2);
    text.undo_last();
    text.print(3);
    int n;
    cin >> n;
    stack<pair<int, int>> cl;
    for(int i=1; i<=n; i++){
        int x;
        cin >> x;
        while(!cl.empty() && cl.top().first>=x){
            cl.pop();
        }
        if(cl.empty())
            cout << 0 << " ";
        else
            cout << cl.top().second << " ";
        cl.push({x, i});
    }

    return 0;
}