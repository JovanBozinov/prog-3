#include <iostream>
using namespace std;
struct Node{
    int data;
    Node* next;
    Node* prev;
    Node(int data=0, Node* next=nullptr, Node* prev=nullptr): data(data), next(next), prev(prev){}
    ~Node(){
        delete next;
    }
};
class Linked_List{
private:
    Node head;
    Node tail;
    int size=0;
    void _cpy(const Linked_List& orig){
        this->head=orig.head;
        this->tail=orig.tail;
        this->size=orig.size;
    }
public:
    Linked_List(const Node& head, const Node& tail): head(head), tail(tail){}
    Linked_List(const Linked_List& orig){
        _cpy(orig);
    }
    ~Linked_List(){}
    Linked_List& operator=(const Linked_List& orig){
        if(this!=&orig)
            _cpy(orig);
        return *this;
    }
    Node* at(int ind){
        Node* cur=head.next;
        for(int i=0; i<ind; i++)
            cur=cur->next;
        return cur;
    }   
    void add_head(Node* node){
        node->next=head.next;
        node->prev=&head;
        head.next->prev=node;
        head.next=node;
        size++;
    }
    void add_tail(Node* node){
        node->next=&tail;
        node->prev=tail.prev;
        tail.prev->next=node;
        tail.prev=node;
        size++;
    }
    void add_ind(Node* node, int ind){
        Node* cur=head.next;
        for(int i=0; i<ind; i++)
            cur=cur->next;
        node->next=cur;
        node->prev=cur->prev;
        cur->prev->next=node;
        cur->prev=node;
        size++;
    }
    void remove(int ind){
        if(ind==0){
            Node* tmp=head.next;
            tmp->next->prev=&head;
            head.next=tmp->next;
            tmp->prev=nullptr;
            tmp->next=nullptr;
            delete tmp;
            size--;
            return;
        }
        if(ind==size-1){
            Node* tmp=tail.prev;
            tail.prev=tmp->prev;
            tmp->prev->next=&tail;
            tmp->prev=nullptr;
            tmp->next=nullptr;
            delete tmp;
            size--;
            return;
        }
        Node* cur=head.next;
        for(int i=0; i<ind; i++)
            cur=cur->next;
        cur->prev->next=cur->next;
        cur->next->prev=cur->prev;
        cur->prev=nullptr;
        cur->next=nullptr;
        delete cur;
        size--;
    }
};
Node* add_s(Node* head, int data){
    Node* node= new Node(data);
    if(!head)
        return node;
    if(node->data<head->data){
        node->next=head;
        head->prev=node;
        return node;
    }
    Node* cur=head;
    while(cur->next){
        if(cur->next->data>node->data){
            node->prev=cur;
            node->next=cur->next;
            cur->next->prev=node;
            cur->next=node;
            return head;
        }
        cur=cur->next;
    }
    cur->next=node;
    node->prev=cur;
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
    Node* node=nullptr;
    while(head){
        swap(head->next, head->prev);
        node=head;
        head=head->prev;
    }
    return node;
}

int main(){
    Node* head=nullptr;
    head=add_s(head, 1);
    head=add_s(head, 2);
    head=add_s(head, 4);
    head=add_s(head, 5);
    print(head);
    head=add_s(head, 3);
    head=add_s(head, 0);
    head=add_s(head, 6);
    print(head);
    head=reverse(head);
    print(head);

    return 0;
}