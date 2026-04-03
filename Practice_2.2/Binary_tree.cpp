#include <iostream>
#include <random>
#include <algorithm>

using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

// Функция для вставки нового узла в бинарное дерево поиска
Node* insert_node(Node* root, int data) {
    if (root == nullptr) {
        Node* new_node = new Node();
        new_node->data = data;
        new_node->left = nullptr;
        new_node->right = nullptr;
        return new_node;
    }

    if (data < root->data) {
        root->left = insert_node(root->left, data);
    } else if (data > root->data) {
        root->right = insert_node(root->right, data);
    }

    return root;
}

// Функция для создания дерева с n случайными узлами
Node* create_tree(){
    cout << "Enter the number of nodes in the tree: ";
    int n;
    cin >> n;
    cout << "Enter value for root node: ";
    int data;
    cin >> data;

    Node* root = new Node();
    root->data = data;
    root->left = nullptr;
    root->right = nullptr;

    cout << "Enter values for the remaining nodes: ";
    for (int i = 1; i < n; ++i) {
        int data;
        cin >> data;
        insert_node(root, data);
    }
    return root;
}

// Функция для печати узлов дерева в порядке возрастания (in-order traversal)
Node* print_nodes(Node* root) {
    if (root == nullptr) {
        return nullptr;
    }

    print_nodes(root->left);
    cout << root->data << " ";
    print_nodes(root->right);

    return root;
}

// Функция для вычисления высоты дерева
int height(Node* root) {
    if (root == nullptr) {
        return 0;
    }

    int left_height = height(root->left);
    int right_height = height(root->right);

    return max(left_height, right_height) + 1;
}

// Функция для поиска узла с заданным значением в бинарном дереве поиска
Node* find_node(Node* root, int data) {
    if (root == nullptr || root->data == data) {
        return root;
    }

    if (data < root->data) {
        return find_node(root->left, data);
    } else {
        return find_node(root->right, data);
    }
}

// Функция для удаления узла с заданным значением из бинарного дерева поиска
Node* delete_node(Node* root, int data) {
    if (root == nullptr) {
        return root;
    }

    if (data < root->data) {
        root->left = delete_node(root->left, data);
    } else if (data > root->data) {
        root->right = delete_node(root->right, data);
    } else {
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        Node* temp = root->right;
        while (temp->left != nullptr) {
            temp = temp->left;
        }
        root->data = temp->data;
        root->right = delete_node(root->right, temp->data);
    }

    return root;
}

// Функция для поиска узла, ближайшего к заданному значению x
Node* find_nearest(Node* root) {
    if (root == nullptr) {
        return nullptr;
    }

    int x;
    cout << "Enter value x: ";
    cin >> x;

    Node* nearest = root;
    int min_diff = abs(root->data - x);

    while (root != nullptr) {
        int diff = abs(root->data - x);
        if (diff < min_diff) {
            min_diff = diff;
            nearest = root;
        } else if (diff == min_diff ){
            min_diff = min(diff, min_diff);
        }

        if (x < root->data) {
            root = root->left;
        } else {
            root = root->right;
        }
    }

    return nearest;
}

int main() {
    Node* root = create_tree();
    cout << find_nearest(root)->data << endl;

    return 0;
}