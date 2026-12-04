#include "../../include/validateTree.h"

int ValidateTree::checkBalanceAndParentPointers(const Node *root, const Node *expectedParent, validationResult &result)
{
    if (!root)
    {
        return -1;
    }

    if (root->getParent() != expectedParent)
    {
        result.hasValidParentPointers = false;
    }

    int left = checkBalanceAndParentPointers(root->getLeft(), root, result);
    int right = checkBalanceAndParentPointers(root->getRight(), root, result);

    int factor = left - right;

    if (factor < -1 || factor > 1)
    {
        result.isBalanced = false;
    }

    return 1 + std::max(left, right);
}

void ValidateTree::checkInOrderAscending(const std::vector<std::pair<unsigned int, unsigned int>> &nodes, validationResult &result)
{
    for (size_t i = 1; i < nodes.size(); ++i)
    {
        if (nodes[i - 1].second == nodes[i].second)
        {
            if (nodes[i - 1].first > nodes[i].first)
            {
                result.inOrderIsAscending = false;
            }
        }

        else
        {
            if (nodes[i - 1].second > nodes[i].second)
            {
                result.inOrderIsAscending = false;
            }
        }
    }
}

validationResult ValidateTree::isValid(const BST &tree)
{
    validationResult result;
    checkBalanceAndParentPointers(tree.getRoot(), nullptr, result);
    checkInOrderAscending(tree.inOrder(), result);
    return result;
}