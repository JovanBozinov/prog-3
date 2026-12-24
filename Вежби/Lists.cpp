#include <iostream>
using namespace std;
struct Node{
    int data;
    Node* next;
    Node(int data=0, Node* next=nullptr): data(data), next(next){}
    ~Node(){
        delete next;
    }
};

Node* add(Node* head, int data){
    Node* n = new Node(data);
    if(!head)
        return n;
    Node* cur=head;
    while(cur->next)
        cur=cur->next;
    cur->next=n;
    return head;
}
Node* del(Node* head, int ind){
    if(!head || ind<0)
        return head;
    if(ind==0){
        Node* tmp=head;
        head=head->next;
        delete tmp;
        return head;
    }
    Node* cur=head;
    for(int i=0; i<ind-1; i++){
        if(!cur->next)
            return head;
        cur=cur->next;
    }
    if(!cur->next)
        return head;
    Node* temp=cur->next;
    cur->next=temp->next;
    delete temp;
    return head;
}
void print(Node* head){
    Node* cur=head;
    while(cur){
        cout << cur->data << " ";
        cur=cur->next;
    }
    cout << '\n';
}
Node* reverse(Node* head){
    if(!head)
        return head;
    Node* prev=nullptr;
    while(head){
        Node* next=head->next;
        head->next=prev;
        prev=head;
        head=next;
    }
    return prev;
}
Node* merge(Node* l1, Node* l2){
    Node dummy;
    Node* tail=&dummy;
    while(l1 && l2){
        if(l1->data<=l2->data){
            tail->next=l1;
            l1=l1->next;
        }
        else{
            tail->next=l2;
            l2=l2->next;
        }
        tail=tail->next;
    }
    tail->next=l1?l1:l2;
    Node* tmp=dummy.next;
    dummy.next=nullptr;
    return tmp;
}
Node* del_back(Node* head, int ind){
    Node* fast=head;
    for(int i=0; i<ind; i++){
        if(!fast)
            return head;
        fast=fast->next;
    }
    if(!fast){
        Node* tmp=head;
        head=head->next;
        tmp->next=nullptr;
        delete tmp;
        return head;
    }
    Node* cur=head;
    while(fast->next){
        fast=fast->next;
        cur=cur->next;
    }
    Node* tmp=cur->next;
    cur->next=tmp->next;
    tmp->next=nullptr;
    delete tmp;
    return head;
}
Node* cicle(Node* head){
    Node* fast=head;
    Node* slow=head;
    while(true){
        if(!fast || !fast->next)
            return nullptr;
        slow=slow->next;
        fast=fast->next->next;
        if(slow==fast)
            break;
    }
    slow=head;
    while(slow!=fast){
        slow=slow->next;
        fast=fast->next;
    }
    return slow;
}
void josephus(Node* head){
    while(head->next!=head){
        cout << head->next->data << " ";
        Node* tmp=head->next;
        head->next=tmp->next;
        tmp->next=nullptr;
        delete tmp;
        head=head->next;
    }
    cout << head->data << '\n';
}

int main(){
    Node* head=nullptr;
    head=add(head, 1);
    head=add(head, 2);
    head=add(head, 3);
    head=add(head, 4);
    print(head);
    head=del(head, 3);
    print(head);
    head=reverse(head);
    print(head);
    head=reverse(head);
    Node* l=nullptr;
    l=add(l, 4);
    l=add(l, 7);
    l=add(l, 10);
    head=merge(head, l);
    print(head);
    head=del_back(head, 6);
    print(head);
    Node* c=cicle(head);
    cout << c << '\n';
    Node* cur=head;
    while(cur->next)
        cur=cur->next;
    cur->next=head;
    josephus(head);

    return 0;
}