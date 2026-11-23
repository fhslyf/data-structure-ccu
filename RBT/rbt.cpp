#include <iostream>
using namespace std;

struct Node {
    int data;
    bool red; // Menggunakan boolean sesuai pseudocode (true = RED, false = BLACK)
    Node *left, *right, *parent;

    Node(int data) {
        this->data = data;
        left = right = parent = nullptr;
        this->red = true; // Node baru selalu berwarna MERAH (red = true)
    }
};

class RedBlackTree {
private:
    Node *root;

    // Rotasi Kiri (rotateToLeft)
    void rotateToLeft(Node *pt) {
        Node *pt_right = pt->right;
        pt->right = pt_right->left;

        if (pt->right != nullptr)
            pt->right->parent = pt;

        pt_right->parent = pt->parent;

        if (pt->parent == nullptr)
            root = pt_right;
        else if (pt == pt->parent->left)
            pt->parent->left = pt_right;
        else
            pt->parent->right = pt_right;

        pt_right->left = pt;
        pt->parent = pt_right;
    }

    // Rotasi Kanan (rotateToRight)
    void rotateToRight(Node *pt) {
        Node *pt_left = pt->left;
        pt->left = pt_left->right;

        if (pt->left != nullptr)
            pt->left->parent = pt;

        pt_left->parent = pt->parent;

        if (pt->parent == nullptr)
            root = pt_left;
        else if (pt == pt->parent->left)
            pt->parent->left = pt_left;
        else
            pt->parent->right = pt_left;

        pt_left->right = pt;
        pt->parent = pt_left;
    }

    // Algoritma Penyeimbang Tree saat Insert (sesuai pseudocode)
    void fixViolation(Node *node) {
        // WHILE root != node AND node.parent.red DO
        while (root != node && node->parent->red) {
            // IF node.parent == node.parent.parent.left DO
            if (node->parent == node->parent->parent->left) {
                Node *uncle = node->parent->parent->right;

                // IF node.parent.parent.right.red DO
                if (uncle != nullptr && uncle->red) {
                    uncle->red = false;
                    node->parent->red = false;
                    node->parent->parent->red = true;
                    node = node->parent->parent;
                } 
                // ELSE DO
                else {
                    // IF node == node.parent.right DO
                    if (node == node->parent->right) {
                        node = node->parent;
                        rotateToLeft(node);
                    }
                    node->parent->red = false;
                    node->parent->parent->red = true;
                    rotateToRight(node->parent->parent);
                }
            } 
            // ELSE DO (opposite of above)
            else {
                Node *uncle = node->parent->parent->left;

                if (uncle != nullptr && uncle->red) {
                    uncle->red = false;
                    node->parent->red = false;
                    node->parent->parent->red = true;
                    node = node->parent->parent;
                } else {
                    if (node == node->parent->left) {
                        node = node->parent;
                        rotateToRight(node);
                    }
                    node->parent->red = false;
                    node->parent->parent->red = true;
                    rotateToLeft(node->parent->parent);
                }
            }
        }
        // root.red = FALSE
        root->red = false;
    }

    // Helper untuk Inorder Traversal
    void inorderHelper(Node *root) {
        if (root == nullptr)
            return;

        inorderHelper(root->left);
        cout << root->data << "(" << (root->red ? "R" : "B") << ") ";
        inorderHelper(root->right);
    }

    // Helper untuk Search
    Node* searchHelper(Node* root, int data) {
        if (root == nullptr || root->data == data)
            return root;

        if (data < root->data)
            return searchHelper(root->left, data);

        return searchHelper(root->right, data);
    }

public:
    RedBlackTree() { root = nullptr; }

    // Fungsi Insert
    void insert(const int &data) {
        Node *node = new Node(data);

        // Insert standar BST
        Node *parent = nullptr;
        Node *current = root;

        while (current != nullptr) {
            parent = current;
            if (node->data < current->data)
                current = current->left;
            else
                current = current->right;
        }

        node->parent = parent;
        if (parent == nullptr)
            root = node;
        else if (node->data < parent->data)
            parent->left = node;
        else
            parent->right = node;

        // Perbaiki struktur dan warna RBT sesuai pseudocode
        fixViolation(node);
    }

    // Fungsi Cetak Inorder
    void inorder() {
        inorderHelper(root);
        cout << endl;
    }

    // Fungsi Pencarian
    bool search(int data) {
        return searchHelper(root, data) != nullptr;
    }
};

int main() {
    RedBlackTree tree;

    int values[] = {10, 20, 30, 15, 25, 5, 1};
    for (int val : values) {
        tree.insert(val);
    }

    cout << "Inorder Traversal (Nilai(Warna)):\n";
    tree.inorder();

    int cari = 15;
    cout << "\nCari angka " << cari << ": " 
         << (tree.search(cari) ? "Ditemukan" : "Tidak Ditemukan") << endl;

    return 0;
}