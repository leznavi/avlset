#include "avlset.h"
#include <stdlib.h>

struct node {
    int32_t key;
    struct node* left;
    struct node* right;
    int height;
    int size;
};

struct AvlSet {
    /* TODO: Выбрать представление и инварианты. */
    struct node* root;
};

AvlSet *avlset_create(void) {
    return calloc(1, sizeof(AvlSet));
}

void tree_clear(struct node *root) {
    if (root == NULL) {
        return;
    }
    tree_clear(root->left);
    tree_clear(root->right);
    free(root);
}

void avlset_clear(AvlSet *set) {
    tree_clear(set->root);
    set->root = NULL;
    /* TODO */
}

void avlset_destroy(AvlSet *set) {
    if (!set)
        return;
    avlset_clear(set);
    free(set);
}

static int height(struct node *node) {
    if (node == NULL) {
        return 0;
    }
    return node-> height;
}

static size_t size(struct node *node) {
    if (node == NULL) {
        return 0;
    }
    return node->size;
}

static void update(struct node *node) {
    int h_left = height(node->left);
    int h_right = height(node->right);

    if (h_left > h_right) {
        node->height = h_left + 1;
    }
    else {
        node->height = h_right +1;
    }

    node->size = size(node->left) + size(node->right) +1;
}

static struct node *rotate_right(struct node *root) {
    struct node *new_root = root->left;

    root->left = new_root->right;
    new_root->right = root;

    update(root);
    update(new_root);
    return new_root;
}

static struct node *rotate_left(struct node *root) {
    struct node *new_root = root->right;

    root->right = new_root->left;
    new_root->left = root;

    update(root);
    update(new_root);
    return new_root;
}

struct node *balance_tree(struct node *root) {
    update(root);
    int balance = height(root->left) - height(root->right);

    if (balance > 1) {
        if (height(root->left->right) > height(root->left->left)) {
            root->left = rotate_left(root->left);
        }
        return rotate_right(root);
    }
    if (balance < -1) {
        if (height(root->right->left) > height(root->right->right)) {
            root->right = rotate_right(root->right);
        }
        return rotate_left(root);
    }
    return root;
}

struct node *avl_insert(struct node *root, int32_t key) {
    if (root == NULL) {
        struct node *mass = malloc(sizeof(struct node));
        if (mass == NULL) {
            return NULL;
        }
        mass->key = key;
        mass->height = 1;
        mass->size = 1;
        mass->left = NULL;
        mass->right = NULL;

        return mass;
    }

    if (root->key == key) {
        return root;
    }
    if (key < root->key) {
        root->left = avl_insert(root->left,key);
    }
    else {
        root->right = avl_insert(root->right, key);
    }
    return balance_tree(root);
}

void avlset_insert(AvlSet *set, int32_t key) {
    set->root = avl_insert(set->root, key);
     /* TODO */
}

static struct node *avl_delete(struct node *root, int32_t key) {
    if (root == NULL) {
        return NULL;
    }

    if (key < root->key) {
        root->left = avl_delete(root->left, key);
    }
    else if (key > root->key) {
        root->right = avl_delete(root->right, key);
    }
    else {
        if (root->left == NULL) {
            struct node *child = root->right;
            free(root);
            return child;
        }
        if (root->right == NULL) {
            struct node *child = root->left;
            free(root);
            return child;
        }

        struct node *next = root->right;
        while (next->left != NULL) {
            next = next->left;
        }

        root->key = next->key;
        root->right = avl_delete(root->right, root->key);
    }

    return balance_tree(root);
}

void avlset_delete(AvlSet *set, int32_t key) {
    set->root = avl_delete(set->root, key);
     /* TODO */
}

bool avlset_exists(const AvlSet *set, int32_t key) {
    const struct node * root = set->root;
    
    while (root != NULL) {

        if (root->key == key) {
        return true;
        }
        if (key < root->key) {
            root = root->left;
        }
        else {
            root = root->right;
        }
    }

    return false; /* TODO */
}

bool avlset_next(const AvlSet *set, int32_t key, int32_t *result) {
    const struct node *root = set->root;
    const struct node *res = NULL;

    while (root != NULL) {
        if (root->key > key) {
            res = root;
            root = root->left;
        }
        else {
            root = root->right;
        }
    }
    if (res != NULL) {
        *result = res->key;
        return true;
    }
    return false; /* TODO */
}

bool avlset_prev(const AvlSet *set, int32_t key, int32_t *result) {
    const struct node * root = set->root;
    const struct node *res = NULL;

    while (root != NULL) {
        if (root->key < key) {
            res = root;
            root = root->right;
        }
        else {
            root = root->left;
        }
    }
    if (res != NULL) {
        *result = res->key;
        return true;
    }
    return false; /* TODO */
}

struct node const *kth(struct node const *root, size_t k) {
    while (root != NULL) {
        size_t left_size = 0;

        if (root->left != NULL) {
            left_size = root->left->size;
        }
        if (k == left_size) {
            return root;
        }
        else if(k<left_size) {
            root = root->left;
        }
        else {
            k -= left_size + 1;
            root = root->right;
        }
    }
    return NULL;
}

bool avlset_kth(const AvlSet *set, uint32_t k, int32_t *result) {
    const struct node *res = kth(set->root,k);
    if (res != NULL) {
        *result = res->key;
        return true;
    }
    return false; /* TODO */
}

size_t rank(struct node const *root, int32_t key) {
    size_t count = 0;

    while (root != NULL) {
        if (key <= root->key) {
            root= root->left;
        }
        else {
            if (root->left != NULL) {
                count += root->left->size;
            }
            count += 1;
            root = root->right;
        }
    }
    return count;
}

uint32_t avlset_rank(const AvlSet *set, int32_t key) {
    return rank(set->root, key); /* TODO */
}

size_t range_count(
    struct node const *root,
    int32_t left,
    int32_t right
) {
   if (left > right || root == NULL) {
       return 0;
   } 
   if (right == INT32_MAX) {
       return root->size - rank(root, left);
   }
   return rank(root, right +1) - rank(root,left);
}

uint32_t avlset_range_count(const AvlSet *set, int32_t left, int32_t right) {
    return range_count(set->root, left, right); /* TODO */
}

int64_t avlset_range_sum(const AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
    return 0; /* TODO */
}

void avlset_delete_range(AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right; /* TODO */
}
