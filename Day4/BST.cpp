#include<iostream>
#include "StackAndQueue.h"
using namespace std;

class TreeNode {
    public:
    int data;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int val) : data(val), left(nullptr), right(nullptr) {}
};


class BinaryTree {
private:
    void destroyTree(TreeNode* Treenode) {
        if (!Treenode) return;
        destroyTree(Treenode->left);
        destroyTree(Treenode->right);
        delete Treenode;
    }

public:
    TreeNode* root;

    BinaryTree() : root(nullptr) {}

    ~BinaryTree() {
        destroyTree(root);
    }

    void insert(int val) {
        TreeNode* newTreeNode = new TreeNode(val);
        if (!root) {
            root = newTreeNode;
            return;
        }

        CircularQueue <TreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            TreeNode* curr = q.front();
            q.pop();

            if (!curr->left) {
                curr->left = newTreeNode;
                return;
            }
            q.push(curr->left);

            if (!curr->right) {
                curr->right = newTreeNode;
                return;
            }
            q.push(curr->right);
        }
    }

};


int maxDepthDFS(TreeNode* root) {
    if (root == nullptr) {
        return 0;
    }
    int l = maxDepthDFS(root->left);
    int r = maxDepthDFS(root->right);
    return 1 + max(l, r);
}

int maxDepthBFS(TreeNode* root) {
    if (root == nullptr) {
        return 0;
    }

    CircularQueue<TreeNode*> q;
    q.push(root);
    int depth = 0;

    while (!q.empty()) {
        int l = q.size();

        for (int i = 0; i < l; ++i) {
            TreeNode* curr = q.front();
            q.pop();

            if (curr->left != nullptr) {
                q.push(curr->left);
            }
            if (curr->right != nullptr) {
                q.push(curr->right);
            }
        }

        depth++;
    }

    return depth;
}


int main(){
    BinaryTree tree;
    tree.insert(1);
    tree.insert(2);
    tree.insert(3);
    tree.insert(4);
    tree.insert(5);

    cout << "DFS Max Depth: " << maxDepthDFS(tree.root) << endl;
    cout << "BFS Max Depth: " << maxDepthBFS(tree.root) << endl;

}