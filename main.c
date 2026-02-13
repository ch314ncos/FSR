#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct Node{
    int height, data;
    struct Node *parent, *left, *right;
} Node;

typedef struct AVLtree{
    Node* root;
} AVLtree;

Node* create_node(int data){
    Node* new_node = malloc(sizeof(Node));
    new_node->parent=NULL;
    new_node->left=NULL;
    new_node->right=NULL;
    new_node->data=data;
    new_node->height=0;

    return new_node;
}

int max(int a, int b){
    return a>b ? a : b;
}

int height(Node* node){
    return node ? node->height : 0;
}

//малое левое / RR-rotation
Node* RRrotation(Node* root){
    int lheight, rheight;
    Node* tmp;
    if (root->parent) {
        if(root == root->parent->left) root->parent->left = root->right;
        else root->parent->right = root->right;
    }
    root->right->parent = root->parent; // changing right child father 
    
    root->parent = root->right; // changing father to right child

    // children swap: right child = left of right, left of right - father (our vertex)
    tmp = root->right->left; 
    root->right->left = root;
    root->right = tmp;
    
    if (root->right) root->right->parent = root;
    
    root = root->parent; // leave the pointer in the same place in the tree

    // recalculate for the old root
    lheight = height(root->left->left);
    rheight = height(root->left->right);
    root->left->height = max(lheight, rheight) + 1;

    // recalculate for the new root
    lheight = height(root->left); // root->left->height
    rheight = height(root->right);
    root->height = max(lheight, rheight) + 1;

    return root;
}

// малое правое / LL-rotation
Node* LLrotation(Node* root){
    int lheight, rheight;
    Node* tmp;
    if (root->parent) {
        if(root == root->parent->left) root->parent->left = root->left;
        else root->parent->right = root->left;
    }
    root->left->parent = root->parent; 

    root->parent = root->left; //change of father of the child on the left
    
    // children swap: left child = right of left, right of left - father (our vertex)
    tmp = root->left->right; 
    root->left->right = root;
    root->left = tmp; 
    
    if (root->left) root->left->parent = root;
    root = root->parent; // leave the pointer in the same place in the tree
    
    // recalculate the height for the previous root
    lheight = height(root->right->left);
    rheight = height(root->right->right);
    root->right->height = max(lheight, rheight) + 1;

    // recalculate for new root
    lheight = height(root->left);
    rheight = height(root->right); //root->right->height
    root->height = max(lheight, rheight) + 1;

    return root;
}

Node* balance(Node *root){
    if (root){
        int lheight, rheight;
        int iheight, eheight; //internal external
    
        // correcting heights
        Node* to_up = root;
        while (to_up){
            lheight = height(to_up->left);
            rheight = height(to_up->right);
            to_up->height = max(lheight, rheight) + 1;
    
            to_up = to_up->parent;
        }
    
        lheight = height(root->left);
        rheight = height(root->right);
        
        // RR or RL - rotation
        if (lheight - rheight == -2){
            iheight = height(root->right->left);
            eheight = height(root->right->right);
            if (iheight > eheight) root->right =LLrotation(root->right);
            root = RRrotation(root);
        }
    
        // LL or LR - rotation
        if (lheight - rheight == 2){
            iheight = height(root->left->right);
            eheight = height(root->left->left);
            if (iheight > eheight) root->left = RRrotation(root->left);
            root = LLrotation(root);
        } 
    }

    return root;
}

Node* insert(Node* root, int data){
    if (!root) root = create_node(data); // go till leaf
    else {
        if (root->data > data) {
            root->left = insert(root->left, data); 
            root->left->parent = root;
        }
        else if (root->data < data){
            root->right= insert(root->right, data); 
            root->right->parent = root;
        }
    }

    return balance(root); 
}

Node* delete(Node* root, int data){
    if (root){
        if (root->data<data) root->right = delete(root->right, data);
        else if (root->data>data) root->left = delete(root->left, data);
        else{
            Node* to_change;
            if (!root->left && !root->right){ // no children
                free(root);
                root=NULL;
            }
            else if(root->left && root->right){ // both children
                to_change = root->left;
                while (to_change->right) // go to the rightmost node in the left subtree
                    to_change = to_change->right;
            
                root->data = to_change->data; 
                root->left = delete(root->left, root->data); // recursively remove the largest in the left subtree
            }
            else{ // one of the children exists
                to_change = root->left ? root->left : root->right;
                to_change->parent = root->parent;
                free(root);
                root = to_change;
            }
        }   
        root = balance(root);
    }

    return root;
}

void search(Node* root, int data){
    if (root){
        if (root->data>data) search(root->left, data);
        else if (root->data <data) search(root->right, data);
        else printf("YES\n");
    }
    else printf("NO\n");
}

void min_elem(Node* root){
    Node* tmp = root;
    if (tmp){
        while(tmp->left)  tmp=tmp->left;
        printf("%d\n", tmp->data);
    }
}

void max_elem(Node* root){
    Node* tmp = root;
    if (tmp){
        while(tmp->right)  tmp=tmp->right;
        printf("%d\n", tmp->data);
    }
}

void in_order_print(Node* root){
    if (root){
        in_order_print(root->left);
        printf("%d ", root->data);
        in_order_print(root->right);
    }
}

void free_avltree(Node *root){
    if (root){
        free_avltree(root->left);
        free_avltree(root->right);
        free(root);
    }
}

int main(void) {
    AVLtree avltree;
    avltree.root=NULL;
    
    char command[30];
    int x, state=1;
    
    while (state){
        scanf("%29s", command);

        if (!strcmp(command, "insert")){
            scanf("%d", &x);
            avltree.root = insert(avltree.root, x);
        }
        else if (!strcmp(command, "delete")){
            scanf("%d", &x);
            avltree.root = delete(avltree.root, x);
        }
        else if (!strcmp(command, "search")){
            scanf("%d", &x);
            search(avltree.root, x);
        }
        else if (!strcmp(command, "min")){
            min_elem(avltree.root);
        }
        else if (!strcmp(command, "max")){
            max_elem(avltree.root);
        }
        else if (!strcmp(command, "print")){
            in_order_print(avltree.root);
            printf("\n");
        }
        else if (!strcmp(command, "exit")){
            state=0;
        }
    }

    

    free_avltree(avltree.root);
    return 0;
}
