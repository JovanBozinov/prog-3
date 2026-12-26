#include <iostream>
#include <queue>
using namespace std;
struct TreeNode{
    int data;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int data): data(data){
        this->left=nullptr;
        this->right=nullptr;
    }
    ~TreeNode(){
        delete this->left;
        delete this->right;
    }
};
TreeNode* merkle(int *arr, int n){
    queue<TreeNode*> red;
    for(int i=0; i<n; i++){
        red.push(new TreeNode(arr[i]));
    }
    while(!red.empty()){
        TreeNode* left;
        TreeNode* right;
        left=red.front();
        red.pop();
        right=red.front();
        red.pop();
        TreeNode* tmp = new TreeNode(left->data+right->data);
        tmp->left=left;
        tmp->right=right;
        red.push(tmp);
        if(red.size()==1)
            break;
    }
    return red.front();
}
void print(TreeNode* root){
    if(!root) 
        return;
    queue<TreeNode*> order;
    order.push(root);
    while(!order.empty()){
        int s=order.size();
        for(int i=0; i<s; i++){
            cout << order.front()->data << " ";
            if(order.front()->left)
                order.push(order.front()->left);
            if(order.front()->right)
                order.push(order.front()->right);
            order.pop();
        }
        cout << '\n';
    }
}

int main(){
    TreeNode* root=nullptr;
    int n;
    cin >> n;
    int a[n];
    for(int i=0; i<n; i++)
        cin >> a[i];
    root=merkle(a, n);
    print(root);

    return 0;
}