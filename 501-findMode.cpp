//
// Created by 11135 on 2021/2/20.
//

#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

  struct TreeNode {
      int val;
      TreeNode *left;
      TreeNode *right;
      TreeNode(int x) : val(x), left(NULL), right(NULL) {}
  };

class Solution {
public:
    vector<int> res;
    int base = 0;
    int count = 0;
    int max_count = 0;
    void update(int x)
    {
        if (count == 0 || x != base)
        {
            base = x;
            count = 1;
        }
        else
        {
            count++;
        }
        if (count == max_count)
        {
            res.push_back(base);
        }
        if (count > max_count)
        {
            max_count = count;
            res = vector<int>{base};
        }


    }



    void dfs(TreeNode *root)
    {
        if (root == nullptr) return;

        dfs(root->left);
        update(root->val);
        dfs(root->right);
    }

    vector<int> findMode(TreeNode* root) {
        res.clear();
        count = 0;
        max_count = 0;
        dfs(root);
        return res;
    }
};
