
#ifndef FACTORY_TREE_H
#define FACTORY_TREE_H

#define NAME_SIZE 50

typedef struct TreeNode {
    char name[NAME_SIZE];
    struct TreeNode* firstChild;
    struct TreeNode* nextSibling;
} TreeNode;
// Function declarations
TreeNode* createNode(const char* name);
void insertChild(TreeNode* parent, TreeNode* child);
TreeNode* buildFactoryTree();
void printTree(TreeNode* root);
#endif
