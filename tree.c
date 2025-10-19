
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tree.h"
TreeNode* createNode(const char* name) {
    TreeNode* new=(TreeNode*)malloc(sizeof(TreeNode));
    if(new==NULL){
        printf("Memory allocation failed.\n");
        exit(1);
    }
    strncpy(new->name,name,NAME_SIZE);//name sie is 50
    new->firstChild=NULL;
    new->nextSibling=NULL;
    return new;
}
//n aray tree insertion 
void insertChild(TreeNode* parent,TreeNode* child){
    if(parent->firstChild==NULL){
        parent->firstChild=child;
    }else{
        TreeNode* current=parent->firstChild;
        //going to the last sibling 
        while(current->nextSibling!=NULL){
            current=current->nextSibling;
        }
        current->nextSibling=child;
    }
}
TreeNode* buildFactoryTree(){
    //root
    TreeNode* root=createNode("Factory");
    //creating first generation nodes
    TreeNode* raw=createNode("Raw Materials Zone");
    TreeNode* assembly=createNode("Assembly Zone");
    TreeNode* qaulity=createNode("Quality Control");
    TreeNode* dispatch=createNode("Dispatch Section");
    //inserting now
    insertChild(root,raw);
    insertChild(root,assembly);
    insertChild(root,qaulity);
    insertChild(root,dispatch);
    //second gen
    TreeNode* robotA = createNode("Robot Arm A");
    TreeNode* robotB = createNode("Robot Arm B");
    //insert to assembly (counted as root now=
    insertChild(assembly, robotA);
    insertChild(assembly, robotB);
    return root;
}
//ai func
void printTree(TreeNode* root) {
    static int level = 0;
    if (!root) return;
    for (int i = 0; i < level; i++) {
        printf("  ");
    }
    printf("|-- %s\n", root->name);
    
    level++;
    printTree(root->firstChild);
    level--;
    printTree(root->nextSibling);
}
