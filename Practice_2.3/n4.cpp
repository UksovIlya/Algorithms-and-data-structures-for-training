#include <iostream>
using namespace std;

struct Node{
    int key;
    Node* left;
    Node* right;
    Node* parent;
    char color; 
};

Node* createNode(Node* root, int key, Node* parent = nullptr){
    if(!root){
        Node* newNode = new Node;
        newNode->key = key;
        newNode->left = nullptr;
        newNode->right = nullptr;
        newNode->parent = parent;
        newNode->color = 'R';
        return newNode;
    }
    if(key < root->key){
        root->left = createNode(root->left, key, root);
    }else if(key > root->key){
        root->right = createNode(root->right, key, root);
    }
    return root;
}

void inorder(Node* root){
    if(root){
        inorder(root->left);
        cout << root->key << "(" << root->color << ") ";
        inorder(root->right);
    }
}

bool checkNoTwoReds(Node* node){
    if(!node) return true;
    if(node->color == 'R'){
        if((node->left && node->left->color == 'R') || (node->right && node->right->color == 'R')){
            return false;
        }
    }
    return checkNoTwoReds(node->left) && checkNoTwoReds(node->right);
}

int Height(Node* node){
    if(!node) return 1;
    int leftHeight = Height(node->left);
    int rightHeight = Height(node->right);
    if(leftHeight != rightHeight || leftHeight == -1) return -1;
    return leftHeight + (node->color == 'B' ? 1 : 0);
}

bool isRBTree(Node* root){
    // Свойство 1: все узлы красные или черные
    if(root && root->color != 'B') return false;
    // Свойство 3: листья черные - да
    // Свойство 4: нет двух красных подряд
    if(!checkNoTwoReds(root)) return false;
    // Свойство 5: одинаковая черная высота
    if(Height(root) == -1) return false;
    return true;
}

int main(){
    Node* root = nullptr;
    int nums[] = {10, 5, 15, 3, 7, 12, 20};
    for(int num : nums){
        root = createNode(root, num);
    }
    
    inorder(root);
    cout << endl;
    
    if(isRBTree(root)){
        cout << "Дерево является красно-черным." << endl;
    }else{
        cout << "Дерево НЕ является красно-черным." << endl;
    }
    
    return 0;
}

