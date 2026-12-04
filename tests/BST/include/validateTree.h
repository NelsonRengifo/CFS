#pragma once

#include "BST.h"

struct validationResult
{
    bool isBalanced = true;
    bool inOrderIsAscending = true;
    bool hasValidParentPointers = true;
};

class ValidateTree
{
private:
    static int checkBalanceAndParentPointers(const Node *root, const Node *expectedParent, validationResult &result);
    static void checkInOrderAscending(const std::vector<std::pair<unsigned int, unsigned int>> &nodes, validationResult &result);

public:
    static validationResult isValid(const BST &tree);
};
