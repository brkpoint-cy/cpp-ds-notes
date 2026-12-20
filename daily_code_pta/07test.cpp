#include <iostream>
#include <vector>
#include <iterator>
#include <deque>
#include <algorithm>


struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

TreeNode* buildTree(const std::vector<int>& arr, std::size_t& index) {
    if (index >= arr.size()) {
        return nullptr;
    }
    if (arr[index] == 0) {
        index++;
        return nullptr;
    }

    TreeNode* node = new TreeNode(arr[index++]);
    node->left = buildTree(arr, index);
    node->right = buildTree(arr, index);
    return node;
}

std::vector<int> levelOrder(TreeNode* root) {
    std::vector<int> result;
    if (!root) return result;
    int level=0;
    std::deque<TreeNode*> q;
    q.push_back(root);

    while (!q.empty()) {
        int levelSize = q.size(); //sum of level
        if(level%2==1) std::reverse(q.begin(),q.end());
        for (int i = 0; i < levelSize; ++i) {
            TreeNode* curr = q.front();
            q.pop_front();
            if(level%2==0){
                if (curr->left) q.push_back(curr->left);
                if (curr->right) q.push_back(curr->right);
            }
            if(level%2==1){
                if (curr->right) q.push_back(curr->right);
                if (curr->left) q.push_back(curr->left);
            }
            result.push_back(curr->val);
        }
        ++level;
    }
    return result;
}
int main() {
    std::istream_iterator<int> begin(std::cin);
    std::istream_iterator<int> end;
    std::vector<int> s(begin, end);
    std::size_t a = 0;
    TreeNode* root = buildTree(s, a);
    for (const auto& level : levelOrder(root)) {
        std::cout << level << ' ';
    }
    return 0;
}