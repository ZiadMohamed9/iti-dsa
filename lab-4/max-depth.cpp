#include <algorithm>
#include <queue>

struct Node
{
    int key;
    Node *left = nullptr;
    Node *right = nullptr;
    explicit Node(int k) : key(k) {}
};

int maxDepthDFDS(const Node *root)
{
    if (!root)
        return 0;
    return 1 + std::max(maxDepthDFDS(root->left), maxDepthDFDS(root->right));
}

int maxDepthBFS(const Node *root)
{
    if (!root)
        return 0;

    std::queue<const Node *> q;
    q.push(root);
    int depth = 0;

    while (!q.empty())
    {
        int levelSize = q.size();
        depth++;

        for (int i = 0; i < levelSize; i++)
        {
            const Node *cur = q.front();
            q.pop();
            if (cur->left)
                q.push(cur->left);
            if (cur->right)
                q.push(cur->right);
        }
    }
    return depth;
}