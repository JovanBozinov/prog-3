#include <iostream>
#include <queue>
#include <stack>
using namespace std;
class Queue{
    stack<int> front;
    stack<int> back;
    int size=0;
    void push(int val){
        if(front.empty() && back.empty())
            front.push(val);
        else if(front.empty() && !back.empty()){
            back.push(val);
        }
        else if(!front.empty() && back.empty()){
            while(!front.empty()){
                back.push(front.top());
                front.pop();
            }
            back.push(val);
        }
        size++;
    }
    void pop(){
        while(!back.empty()){
            front.push(back.top());
            back.pop();
        }
        front.pop();
        size--;
    }
    int front(){
        while(!back.empty()){
            front.push(back.top());
            back.pop();
        }
        return front.top();
    }
    int back(){
        while(!front.empty()){
            back.push(front.top());
            front.pop();
        }
        return back.top();
    }
};

int main(){
    queue<int> student;
    queue<int> sendvic;
    int n;
    cin >> n;
    for(int i=0; i<n; i++){
        int x;
        cin >> x;
        student.push(x);
    }
    for(int i=0; i<n; i++){
        int x;
        cin >> x;
        sendvic.push(x);
    }
    int br=0;
    while(!student.empty()){
        if(br==student.size())
            break;
        if(student.front()==sendvic.front()){
            student.pop();
            sendvic.pop();
            br=0;
        }
        else{
            student.push(student.front());
            student.pop();
            br++;
        }
    }
    cout << br;

    return 0;
}