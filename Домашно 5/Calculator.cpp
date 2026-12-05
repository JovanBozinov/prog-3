#include <iostream>
#include <stack>
#include <string>
using namespace std;
float opredeli(string& izraz, stack<float>& numbers, stack<char>& operators){
    for(int i=0; i<izraz.size(); i++){
        if (izraz[i]=='+' || izraz[i]=='-' || izraz[i]=='*' || izraz[i]=='/')
            operators.push(izraz[i]);
        if (izraz[i]!='+' && izraz[i]!='-' && izraz[i]!='*' && izraz[i]!='/'){
            int j=i;
            string s="";
            while(izraz[j]!='+' && izraz[j]!='-' && izraz[j]!='*' && izraz[j]!='/' && j<izraz.size()){
                s+=izraz[j];
                j++;
            }
            numbers.push(stof(s));
            if(!operators.empty() && operators.top()=='-'){
                operators.top()='+';
                numbers.top()=-numbers.top();
            }
            i=j-1;
            if(!operators.empty() && operators.top()=='*'){
                float a, b;
                a=numbers.top();
                numbers.pop();
                b=numbers.top();
                numbers.pop();
                numbers.push(b*a);
                operators.pop();
            }
            if(!operators.empty() && operators.top()=='/'){
                float a, b;
                a=numbers.top();
                numbers.pop();
                b=numbers.top();
                numbers.pop();
                numbers.push(b/a);
                operators.pop();
            }
        }
    }
    while(!operators.empty()){
        float a, b;
        a=numbers.top();
        numbers.pop();
        b=numbers.top();
        numbers.pop();
        numbers.push(b+a);
        operators.pop();
    }
    return numbers.top();
}

int main(){
    stack<float> numbers;
    stack<char> operators;
    string izraz;
    cin >> izraz;
    float res=opredeli(izraz, numbers, operators);
    cout << res;

    return 0;
}