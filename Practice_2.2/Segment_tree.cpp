#include <iostream>
#include <algorithm>

using namespace std;

struct Node {
    int keyMin;
    int keyMax;
    Node* left;
    Node* right;
};

// Создание сегментного дерева из промежутка [left, right] массива.
Node* create_segment_tree(int arr[], int left, int right) {
    if (left > right) {
        return nullptr;
    }

    Node* node = new Node();
    if (left == right) {
        node->keyMin = arr[left];
        node->keyMax = arr[left];
        node->left = nullptr;
        node->right = nullptr;
        return node;
    }

    int mid = (left + right) / 2;
    node->left = create_segment_tree(arr, left, mid);
    node->right = create_segment_tree(arr, mid + 1, right);

    node->keyMin = min(node->left->keyMin, node->right->keyMin);
    node->keyMax = max(node->left->keyMax, node->right->keyMax);
    return node;
}

// Вывод значений дерева в порядке симметричного обхода.
void printTree(Node* node) {
    if (node == nullptr) {
        return;
    }
    printTree(node->left);
    cout << "[" << node->keyMin << ", " << node->keyMax << "] ";
    printTree(node->right);
}

// Запрос суммы на отрезке [a,b] через рекурсивный обход дерева.
int query_sum(Node* node, int l, int r, int a, int b, int arr[]) {
    if (node == nullptr || a > r || b < l) {
        return 0;
    }
    if (a <= l && r <= b) {
        if (l == r) {
            return arr[l];
        }
    }
    int mid = (l + r) / 2;
    return query_sum(node->left, l, mid, a, b, arr) +
           query_sum(node->right, mid + 1, r, a, b, arr);
}

// Запрос минимума на отрезке [a,b].
int query_min(Node* node, int l, int r, int a, int b) {
    if (node == nullptr || a > r || b < l) {
        return 1;
    }
    if (a <= l && r <= b) {
        return node->keyMin;
    }
    int mid = (l + r) / 2;
    return min(query_min(node->left, l, mid, a, b),
               query_min(node->right, mid + 1, r, a, b));
}

// Запрос максимума на отрезке [a,b].
int query_max(Node* node, int l, int r, int a, int b) {
    if (node == nullptr || a > r || b < l) {
        return INT_MIN;
    }
    if (a <= l && r <= b) {
        return node->keyMax;
    }
    int mid = (l + r) / 2;
    return max(query_max(node->left, l, mid, a, b),
               query_max(node->right, mid + 1, r, a, b));
}

// Подсчёт количества чётных чисел на отрезке [a,b].
int query_even_count(Node* node, int l, int r, int a, int b, int arr[]) {
    if (node == nullptr || a > r || b < l) {
        return 0;
    }
    if (l == r) {
        return (arr[l] % 2 == 0) ? 1 : 0;
    }
    int mid = (l + r) / 2;
    return query_even_count(node->left, l, mid, a, b, arr) +
           query_even_count(node->right, mid + 1, r, a, b, arr);
}

// Подсчёт количества нечётных чисел на отрезке [a,b].
int query_odd_count(Node* node, int l, int r, int a, int b, int arr[]) {
    if (node == nullptr || a > r || b < l) {
        return 0;
    }
    if (l == r) {
        return (arr[l] % 2 != 0) ? 1 : 0;
    }
    int mid = (l + r) / 2;
    return query_odd_count(node->left, l, mid, a, b, arr) +
           query_odd_count(node->right, mid + 1, r, a, b, arr);
}

// Тесты 
int main() {
    int arr[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int n = sizeof(arr) / sizeof(arr[0]);
    Node* root = create_segment_tree(arr, 0, n - 1);

    cout << "Segment tree (in-order): ";
    printTree(root);
    cout << "\n";

    int l = 2, r = 5;
    cout << "Test range [" << l << "," << r << "]:\n";
    cout << "  sum = " << query_sum(root, 0, n - 1, l, r, arr) << " (expected 18)\n";
    cout << "  min = " << query_min(root, 0, n - 1, l, r) << " (expected 3)\n";
    cout << "  max = " << query_max(root, 0, n - 1, l, r) << " (expected 6)\n";
    cout << "  even count = " << query_even_count(root, 0, n - 1, l, r, arr) << " (expected 2)\n";
    cout << "  odd count = " << query_odd_count(root, 0, n - 1, l, r, arr) << " (expected 2)\n";

    return 0;
}