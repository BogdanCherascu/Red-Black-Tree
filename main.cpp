#include <iostream>

using namespace std;

enum Color { RED, BLACK };


struct Node {
    int val;
    Color color;
    Node *left, *right, *parent;

    Node(int val) : val(val), color(RED), left(nullptr), right(nullptr), parent(nullptr) {}
};


class RedBlackTree {
private:
    Node* root;
    Node* NIL;

    void leftRotate(Node* x);
    void rightRotate(Node* x);
    void insertFixUp(Node* z);
    void inorderTraversal(Node* node);
    void preorderTraversal(Node* node);
    void postorderTraversal(Node* node);
    void transplant(Node* u, Node* v);
    Node *minimum(Node *node);


public:
    RedBlackTree() {
        NIL = new Node(0);
        NIL->color = BLACK;
        NIL->left = NIL->right = nullptr;
        root = NIL;
    }
    void insert(int val);
    void inorder();
    void preorder();
    void postorder();
    void deleteNode(int val);

    void deleteFixUp(Node *x);

    Node* search(int val);
    bool isNil(Node* node);

};


//inserare
void RedBlackTree::insert(int val) {
    Node* z = new Node(val);
    z->left = z->right = NIL;

    Node* y = nullptr;
    Node* x = root;

    while (x != NIL) {
        y = x;
        if (z->val < x->val)
            x = x->left;
        else
            x = x->right;
    }

    z->parent = y;
    if (y == nullptr)
        root = z;
    else if (z->val < y->val)
        y->left = z;
    else
        y->right = z;

    z->color = RED;
    insertFixUp(z);
}

//inserare fix up
void RedBlackTree::insertFixUp(Node* z) {
    while (z->parent != nullptr && z->parent->color == RED) {
        if (z->parent == z->parent->parent->left) {
            Node* y = z->parent->parent->right;

            if (y->color == RED) {

                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->right) {

                    z = z->parent;
                    leftRotate(z);
                }

                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                rightRotate(z->parent->parent);
            }
        } else {

            Node* y = z->parent->parent->left;

            if (y->color == RED) {

                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->left) {

                    z = z->parent;
                    rightRotate(z);
                }

                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                leftRotate(z->parent->parent);
            }
        }
    }

    root->color = BLACK;
}

//left rotate
void RedBlackTree::leftRotate(Node* x) {
    Node* y = x->right;
    x->right = y->left;

    if (y->left != NIL)
        y->left->parent = x;

    y->parent = x->parent;

    if (x->parent == nullptr)
        root = y;
    else if (x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;

    y->left = x;
    x->parent = y;
}

// right rotate
void RedBlackTree::rightRotate(Node* x) {
    Node* y = x->left;
    x->left = y->right;

    if (y->right != NIL)
        y->right->parent = x;

    y->parent = x->parent;

    if (x->parent == nullptr)
        root = y;
    else if (x == x->parent->right)
        x->parent->right = y;
    else
        x->parent->left = y;

    y->right = x;
    x->parent = y;
}
//cautare
Node* RedBlackTree::search(int val) {
    Node* current = root;

    while (current != NIL && val != current->val) {
        if (val < current->val)
            current = current->left;
        else
            current = current->right;
    }

    return current;  
}

bool RedBlackTree::isNil(Node* node) {
    return node == NIL;
}

//inorder
void RedBlackTree::inorderTraversal(Node* node) {
    if (node != NIL) {
        inorderTraversal(node->left);
        cout << node->val << (node->color == RED ? "R " : "B ");
        inorderTraversal(node->right);
    }
}

void RedBlackTree::inorder() {
    inorderTraversal(root);
    cout << std::endl;
}

//preorder
void RedBlackTree::preorderTraversal(Node* node) {
    if (node != NIL) {
        cout << node->val << (node->color == RED ? "R " : "B ");
        preorderTraversal(node->left);
        preorderTraversal(node->right);
    }
}

void RedBlackTree::preorder() {
    preorderTraversal(root);
    cout << std::endl;
}

//postorder
void RedBlackTree::postorderTraversal(Node* node) {
    if (node != NIL) {
        postorderTraversal(node->left);
        postorderTraversal(node->right);
        cout << node->val << (node->color == RED ? "R " : "B ");
    }
}

void RedBlackTree::postorder() {
    postorderTraversal(root);
    cout << std::endl;
}

//transplant
void RedBlackTree::transplant(Node* u, Node* v) {
    if (u->parent == nullptr)
        root = v;
    else if (u == u->parent->left)
        u->parent->left = v;
    else
        u->parent->right = v;

    v->parent = u->parent;
}

//minim pentru delete
Node* RedBlackTree::minimum(Node* node) {
    while (node->left != NIL)
        node = node->left;
    return node;
}

//delete
void RedBlackTree::deleteNode(int val) {
    Node* z = search(val);

    if (isNil(z)) {
        cout << "Numarul " << val << " nu a fost gasit.\n";
        return;
    }

    Node* y = z;
    Color originalColor = y->color;
    Node* x;
    if (z->left == NIL) {
        x = z->right;
        transplant(z, z->right);
    } else if (z->right == NIL) {
        x = z->left;
        transplant(z, z->left);
    } else {
        y = minimum(z->right);
        originalColor = y->color;
        x = y->right;

        if (y->parent == z) {
            x->parent = y;
        } else {
            transplant(y, y->right);
            y->right = z->right;
            y->right->parent = y;
        }

        transplant(z, y);
        y->left = z->left;
        y->left->parent = y;
        y->color = z->color;
    }

    delete z;

    if (originalColor == BLACK) {
        deleteFixUp(x);
    }
}

//delete fix up
void RedBlackTree::deleteFixUp(Node* x) {
    while (x != root && x->color == BLACK) {
        if (x == x->parent->left) {
            Node* w = x->parent->right;

            if (w->color == RED) {

                w->color = BLACK;
                x->parent->color = RED;
                leftRotate(x->parent);
                w = x->parent->right;
            }

            if (w->left->color == BLACK && w->right->color == BLACK) {

                w->color = RED;
                x = x->parent;
            } else {
                if (w->right->color == BLACK) {

                    w->left->color = BLACK;
                    w->color = RED;
                    rightRotate(w);
                    w = x->parent->right;
                }


                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->right->color = BLACK;
                leftRotate(x->parent);
                x = root;
            }

        } else {

            Node* w = x->parent->left;

            if (w->color == RED) {

                w->color = BLACK;
                x->parent->color = RED;
                rightRotate(x->parent);
                w = x->parent->left;
            }

            if (w->left->color == BLACK && w->right->color == BLACK) {

                w->color = RED;
                x = x->parent;
            } else {
                if (w->left->color == BLACK) {

                    w->right->color = BLACK;
                    w->color = RED;
                    leftRotate(w);
                    w = x->parent->left;
                }


                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->left->color = BLACK;
                rightRotate(x->parent);
                x = root;
            }
        }
    }

    x->color = BLACK;
}


int main() {
    RedBlackTree tree;
    int choice, value;

    while (true) {
        cout << "\n--- MENIU ---\n";
        cout << "1. Inserare\n";
        cout << "2. Cautare\n";
        cout << "3. Stergere\n";
        cout << "4. Afisare\n";
        cout << "5. Iesire\n";
        cout << "Alege optiunea: ";
        cin >>  choice;

        switch (choice) {
            case 1:  
                int count;
                cout << "Cate numere doresti sa inserezi? ";
                cin >>  count;

                for (int i = 0; i < count; ++i) {
                    cout << "Numar " << i + 1 << ": ";
                    cin >>  value;
                    tree.insert(value);
            }
                break;

            case 2:  
                cout << "Valoare de cautat: ";
                cin >>  value;
                if (!tree.isNil(tree.search(value)))
                    cout << "Valoarea " << value << " a fost gasita.\n";
                else
                    cout << "Valoarea " << value << " NU exista.\n";
                break;

            case 3:  
                cout << "Valoare de sters: ";
                cin >>  value;
                tree.deleteNode(value);
                break;

            case 4: 
                int afisOpt;
                cout << "\nTip afisare:\n";
                cout << "1. In-order\n";
                cout << "2. Pre-order\n";
                cout << "3. Post-order\n";
                cout << "Alege optiunea: ";
                cin >>  afisOpt;

                switch (afisOpt) {
                    case 1:
                        tree.inorder();
                        break;
                    case 2:
                        tree.preorder();
                        break;
                    case 3:
                        tree.postorder();
                        break;
                    default:
                        cout << "Optiune invalida.\n";
                        break;
                }
                break;

            case 5: 
                cout << "Iesire...\n";
                return 0;

            default:
                cout << "Optiune invalida.\n";
        }
    }

    return 0;
}

