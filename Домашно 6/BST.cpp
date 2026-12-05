#include <iostream>
#include <vector>
#include <stack>
#include <queue>
#include <cmath>
using namespace std;
struct TreeNode{
    int data;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int data): data(data){this->left=this->right=nullptr;}
};
int BSTsize(TreeNode*& root){
    if(!root)
        return 0;
    return 1+BSTsize(root->left)+BSTsize(root->right);
}
int BSTsum(TreeNode*& root){
    if(!root)
        return 0;
    return root->data+BSTsum(root->left)+BSTsum(root->right);
}

void AddNode(TreeNode*& root, int& data){
    if(data<root->data){
        if(root->left)
            AddNode(root->left, data);
        if(!root->left)
            root->left=new TreeNode(data);
    }
    if(data>root->data){
        if(root->right)
            AddNode(root->right, data);
        if(!root->right)
            root->right=new TreeNode(data);
    }
}
void deleteBST(TreeNode*& root){
    if(root->left) deleteBST(root->left);
    if(root->right) deleteBST(root->right); 
    delete root;
    root=nullptr;
}

void traverseLOD_r(TreeNode*& root){
    if(root->left) traverseLOD_r(root->left);
    cout << root->data << " ";
    if(root->right) traverseLOD_r(root->right);
}
void traverseLOD_i(TreeNode*& root){
    stack<TreeNode*> next;
    TreeNode* t=root;
    while(t || !next.empty()){
        while(t){
            next.push(t);
            t=t->left;
        } 
        t=next.top();
        next.pop();
        cout << t->data << " ";
        t=t->right;
    }
    cout << '\n';
}
void traverseDOL_r(TreeNode*& root){
    if(root->right) traverseDOL_r(root->right);
    cout << root->data << " ";
    if(root->left) traverseDOL_r(root->left);
}
void traverseDOL_i(TreeNode*& root){
    stack<TreeNode*> next;
    TreeNode* t=root;
    while(t || !next.empty()){
        while(t){
            next.push(t);
            t=t->right;
        }
        t=next.top();
        next.pop();
        cout << t->data << " ";
        t=t->left;
    }
    cout << '\n';
}
void traverseOLD_r(TreeNode*& root){
    cout << root->data << " ";
    if(root->left) traverseOLD_r(root->left);
    if(root->right) traverseOLD_r(root->right);
}
void traverseOLD_i(TreeNode*& root){
    stack<TreeNode*> next;
    TreeNode* t=root;
    while(t || !next.empty()){
        while(t){
            cout << t->data << " ";
            next.push(t);
            t=t->left;
        }
        t=next.top();
        next.pop();
        t=t->right;
    }
    cout << '\n';
}

void printBST(TreeNode*& root){
    queue<TreeNode*> next;
    next.push(root);
    while(!next.empty()){
        int k=next.size();
        for(int i=0; i<k; i++){
            if(next.front()->left)
            next.push(next.front()->left);
            if(next.front()->right)
            next.push(next.front()->right);
            cout << next.front()->data << " ";
            next.pop();
        }
        cout << '\n';
    }
}

void convert(TreeNode*& root, vector<TreeNode*>& arr, int i=1){
    arr[1]=root;
    for(int i=1; i<arr.size(); i++){
        if(arr[i]){
            if(arr[i]->left)
                arr[2*i]=arr[i]->left;
            if(arr[i]->right)
                arr[2*i+1]=arr[i]->right;
        }
    }
}

void FindMin(TreeNode*& root){
    if(root->left)
        FindMin(root->left);
    else
        cout << root->data << '\n';
}
void FindMax(TreeNode*& root){
    if(root->right)
        FindMax(root->right);
    else
        cout << root->data << '\n';
}
void FindAvg(TreeNode*& root){
    float avg=static_cast<float>(BSTsum(root))/BSTsize(root);
    cout << avg << '\n';
}

int main(){
    vector<int> v={6, 4, 10, 8, 5, 2, 11};
    TreeNode* root=new TreeNode(v[0]);
    for(int i=1; i<v.size(); i++)
        AddNode(root, v[i]);
    vector<TreeNode*> BSTarr(pow(2, BSTsize(root)), nullptr);
    traverseLOD_r(root); cout << '\n';
    traverseLOD_i(root); 
    traverseDOL_r(root); cout << '\n';
    traverseDOL_i(root);
    traverseOLD_r(root); cout << '\n';
    traverseOLD_i(root);
    printBST(root);
    FindMax(root);
    FindMin(root);
    FindAvg(root);
    convert(root, BSTarr);
    for(int i=1; i<BSTarr.size(); i++){
        if(BSTarr[i])
            cout << BSTarr[i]->data << " ";
        else
            cout << " ";
    }

    deleteBST(root);

    return 0;
}