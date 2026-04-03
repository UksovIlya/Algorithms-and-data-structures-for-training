#include <iostream>

using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

// Функция для создания ортогонального дерева из массива
Node* create_ortogonal_tree(int arr[], int left, int right) {
    if (left > right) {
        return nullptr;
    }

    int mid = (left + right) / 2;
    Node* node = new Node();
    node->data = arr[mid];
    node->left = create_ortogonal_tree(arr, left, mid - 1);
    node->right = create_ortogonal_tree(arr, mid + 1, right);
    return node;
}

// Функция для печати узлов ортогонального дерева в порядке возрастания (in-order traversal)
void print_ortogonal_tree(Node* root) {
    if (root == nullptr) {
        return;
    }
    print_ortogonal_tree(root->left);
    cout << root->data << " ";
    print_ortogonal_tree(root->right);
}

int main(){
    int arr[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int n = sizeof(arr) / sizeof(arr[0]);
    Node* root = create_ortogonal_tree(arr, 0, n - 1);


    return 0;
}