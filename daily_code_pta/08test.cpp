#include <iostream>
#include <vector>
#include <iterator>
#include <queue>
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

std::vector<std::vector<int>> levelOrder(TreeNode* root) {
    std::vector<std::vector<int>> result;
    if (!root) return result;
    std::queue<TreeNode*> q;
    q.push(root);

    while (!q.empty()) {
        int levelSize = q.size(); //sum of level
        for (int i = 0; i < levelSize; ++i) {
            TreeNode* curr = q.front();
            q.pop();
            if (curr->left) q.push(curr->left);
            if (curr->right) q.push(curr->right);
            result.push_back(curr->val);
        }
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