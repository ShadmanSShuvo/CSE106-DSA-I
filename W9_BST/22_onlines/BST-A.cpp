#include <stdio.h>
#include <stdlib.h>

struct Node {
  int data;
  struct Node *left;
  struct Node *right;
};

Node *lca(Node *node, int a, int b) {
  if (node == NULL)
    return NULL;

  // If both a and b are smaller than node, go left
  if (a < node->data && b < node->data) {
    return lca(node->left, a, b);
  }
  // If both a and b are larger than node, go right
  else if (a > node->data && b > node->data) {
    return lca(node->right, a, b);
  }
  // If one is smaller and one is larger, or one equals node, this is LCA
  else {
    return node;
  }
}

/*
public TreeNode lowestCommonAncestor(TreeNode root, TreeNode E, TreeNode q) {
if(root == null) return null;
int curr = root.val;
if(curr < p.val && curr < q.val) {
return LowestCommonAncestor(root.right, p, q);
ff(curr > p. val sid curr > a.val) &
return lowestCommonAncestor(root.left, p, q);
}
return root;
}
*/