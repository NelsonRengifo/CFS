#include "../include/insertSuite.h"
#include "../include/jobGenerator.h"
#include "../include/validateTree.h"
#include <iostream>

/*
    Rotation Tests
*/

bool testRLRotationDeepInTreeWithLeftSubtree()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 8;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 30, 20, 40, 10, 50, 45, 60, 42

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(30);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(20);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(40);

    Job D('A', 100);
    D.setId(jobId++);
    D.updateVRuntime(10);

    Job E('E', 100);
    E.setId(jobId++);
    E.updateVRuntime(50);

    Job F('F', 100);
    F.setId(jobId++);
    F.updateVRuntime(45);

    Job G('G', 100);
    G.setId(jobId++);
    G.updateVRuntime(60);

    Job H('H', 100);
    H.setId(jobId++);
    H.updateVRuntime(42);

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);
    tree.insert(&E, 1024);
    tree.insert(&F, 1024);
    tree.insert(&G, 1024);
    tree.insert(&H, 1024);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getJob() != &A)
    {
        return false;
    }

    if (root->getLeft()->getJob() != &B)
    {
        return false;
    }

    if (root->getRight()->getJob() != &F)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getJob() != &C)
    {
        return false;
    }

    if (root->getRight()->getRight()->getJob() != &E)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getRight()->getJob() != &H)
    {
        return false;
    }

    if (root->getRight()->getRight()->getRight()->getJob() != &G)
    {
        return false;
    }

    if (tree.treeSize() != expectedSize)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    return true;
}

bool testRLRotationDeepInTreeWithRightSubtree()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 8;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 30, 20, 40, 10, 50, 45, 60, 48

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(30);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(20);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(40);

    Job D('A', 100);
    D.setId(jobId++);
    D.updateVRuntime(10);

    Job E('E', 100);
    E.setId(jobId++);
    E.updateVRuntime(50);

    Job F('F', 100);
    F.setId(jobId++);
    F.updateVRuntime(45);

    Job G('G', 100);
    G.setId(jobId++);
    G.updateVRuntime(60);

    Job H('H', 100);
    H.setId(jobId++);
    H.updateVRuntime(48);

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);
    tree.insert(&E, 1024);
    tree.insert(&F, 1024);
    tree.insert(&G, 1024);
    tree.insert(&H, 1024);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getJob() != &A)
    {
        return false;
    }

    if (root->getLeft()->getJob() != &B)
    {
        return false;
    }

    if (root->getRight()->getJob() != &F)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getJob() != &C)
    {
        return false;
    }

    if (root->getRight()->getRight()->getJob() != &E)
    {
        return false;
    }

    if (root->getRight()->getRight()->getLeft()->getJob() != &H)
    {
        return false;
    }

    if (root->getRight()->getRight()->getRight()->getJob() != &G)
    {
        return false;
    }

    if (tree.treeSize() != expectedSize)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    return true;
}

bool testRLRotationAtRootWithLeftSubtree()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 6;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 40, 30, 50, 45, 60, 42

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(40);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(30);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(50);

    Job D('D', 100);
    D.setId(jobId++);
    D.updateVRuntime(45);

    Job E('E', 100);
    E.setId(jobId++);
    E.updateVRuntime(60);

    Job F('F', 100);
    F.setId(jobId++);
    F.updateVRuntime(42);

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);
    tree.insert(&E, 1024);
    tree.insert(&F, 1024);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getJob() != &D)
    {
        return false;
    }

    if (root->getLeft()->getJob() != &A)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getJob() != &B)
    {
        return false;
    }

    if (root->getRight()->getJob() != &C)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getJob() != &F)
    {
        return false;
    }

    if (root->getRight()->getRight()->getJob() != &E)
    {
        return false;
    }

    if (tree.treeSize() != expectedSize)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    return true;
}

bool testRLRotationAtRootWithRightSubtree()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 6;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 40, 30, 50, 45, 60, 48

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(40);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(30);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(50);

    Job D('D', 100);
    D.setId(jobId++);
    D.updateVRuntime(45);

    Job E('E', 100);
    E.setId(jobId++);
    E.updateVRuntime(60);

    Job F('F', 100);
    F.setId(jobId++);
    F.updateVRuntime(48);

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);
    tree.insert(&E, 1024);
    tree.insert(&F, 1024);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getJob() != &D)
    {
        return false;
    }

    if (root->getLeft()->getJob() != &A)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getJob() != &B)
    {
        return false;
    }

    if (root->getRight()->getJob() != &C)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getJob() != &F)
    {
        return false;
    }

    if (root->getRight()->getRight()->getJob() != &E)
    {
        return false;
    }

    if (tree.treeSize() != expectedSize)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    return true;
}

bool testRLRotationDeepInTree()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 5;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 40, 30, 50, 60, 55

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(40);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(30);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(50);

    Job D('D', 100);
    D.setId(jobId++);
    D.updateVRuntime(60);

    Job E('E', 100);
    E.setId(jobId++);
    E.updateVRuntime(55);

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);
    tree.insert(&E, 1024);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getJob() != &A)
    {
        return false;
    }

    if (root->getLeft()->getJob() != &B)
    {
        return false;
    }

    if (root->getRight()->getJob() != &E)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getJob() != &C)
    {
        return false;
    }

    if (root->getRight()->getRight()->getJob() != &D)
    {
        return false;
    }

    if (tree.treeSize() != expectedSize)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    return true;
}

bool testRLRotationAtRoot()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 3;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(50);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(60);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(55);

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getJob() != &C)
    {
        return false;
    }

    if (root->getParent() != nullptr)
    {
        return false;
    }

    if (root->getLeft()->getJob() != &A)
    {
        return false;
    }

    if (root->getRight()->getJob() != &B)
    {
        return false;
    }

    if (tree.treeSize() != expectedSize)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    return true;
}

bool testLRRotationDeepInTreeWithRightSubtree()
{
    unsigned int jobId = 1;
    unsigned int expectedSize = 11;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 60, 50, 70, 30, 25, 55, 65, 80, 40, 90, 45

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(60);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(50);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(70);

    Job D('D', 100);
    D.setId(jobId++);
    D.updateVRuntime(30);

    Job E('E', 100);
    E.setId(jobId++);
    E.updateVRuntime(55);

    Job F('F', 100);
    F.setId(jobId++);
    F.updateVRuntime(65);

    Job G('G', 100);
    G.setId(jobId++);
    G.updateVRuntime(80);

    Job H('H', 100);
    H.setId(jobId++);
    H.updateVRuntime(25);

    Job I('I', 100);
    I.setId(jobId++);
    I.updateVRuntime(40);

    Job J('J', 100);
    J.setId(jobId++);
    J.updateVRuntime(90);

    Job K('K', 100);
    K.setId(jobId++);
    K.updateVRuntime(45);

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);
    tree.insert(&E, 1024);
    tree.insert(&F, 1024);
    tree.insert(&G, 1024);
    tree.insert(&H, 1024);
    tree.insert(&I, 1024);
    tree.insert(&J, 1024);
    tree.insert(&K, 1024);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getJob() != &A)
    {
        return false;
    }

    if (root->getLeft()->getJob() != &I)
    {
        return false;
    }

    if (root->getRight()->getJob() != &C)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getJob() != &D)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getJob() != &B)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getLeft()->getJob() != &H)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getLeft()->getJob() != &K)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getRight()->getJob() != &E)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getJob() != &F)
    {
        return false;
    }

    if (root->getRight()->getRight()->getJob() != &G)
    {
        return false;
    }

    if (root->getRight()->getRight()->getRight()->getJob() != &J)
    {
        return false;
    }

    if (tree.treeSize() != expectedSize)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    return true;
}

bool testLRRotationDeepInTreeWithLeftSubtree()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 11;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 60, 50, 70, 30, 25, 55, 65, 80, 40, 90, 35

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(60);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(50);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(70);

    Job D('D', 100);
    D.setId(jobId++);
    D.updateVRuntime(30);

    Job E('E', 100);
    E.setId(jobId++);
    E.updateVRuntime(55);

    Job F('F', 100);
    F.setId(jobId++);
    F.updateVRuntime(65);

    Job G('G', 100);
    G.setId(jobId++);
    G.updateVRuntime(80);

    Job H('H', 100);
    H.setId(jobId++);
    H.updateVRuntime(25);

    Job I('I', 100);
    I.setId(jobId++);
    I.updateVRuntime(40);

    Job J('J', 100);
    J.setId(jobId++);
    J.updateVRuntime(90);

    Job K('K', 100);
    K.setId(jobId++);
    K.updateVRuntime(35);

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);
    tree.insert(&E, 1024);
    tree.insert(&F, 1024);
    tree.insert(&G, 1024);
    tree.insert(&H, 1024);
    tree.insert(&I, 1024);
    tree.insert(&J, 1024);
    tree.insert(&K, 1024);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getJob() != &A)
    {
        return false;
    }

    if (root->getLeft()->getJob() != &I)
    {
        return false;
    }

    if (root->getRight()->getJob() != &C)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getJob() != &D)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getJob() != &B)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getLeft()->getJob() != &H)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getRight()->getJob() != &K)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getRight()->getJob() != &E)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getJob() != &F)
    {
        return false;
    }

    if (root->getRight()->getRight()->getJob() != &G)
    {
        return false;
    }

    if (root->getRight()->getRight()->getRight()->getJob() != &J)
    {
        return false;
    }

    if (tree.treeSize() != expectedSize)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    return true;
}

bool testLRRotationAtRootWithRightSubtree()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 6;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 30, 70, 20, 40, 45

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(50);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(30);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(70);

    Job D('D', 100);
    D.setId(jobId++);
    D.updateVRuntime(20);

    Job E('E', 100);
    E.setId(jobId++);
    E.updateVRuntime(40);

    Job F('F', 100);
    F.setId(jobId++);
    F.updateVRuntime(45);

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);
    tree.insert(&E, 1024);
    tree.insert(&F, 1024);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getJob() != &E)
    {
        return false;
    }

    if (root->getLeft()->getJob() != &B)
    {
        return false;
    }

    if (root->getRight()->getJob() != &A)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getJob() != &D)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getJob() != &F)
    {
        return false;
    }

    if (root->getRight()->getRight()->getJob() != &C)
    {
        return false;
    }

    if (tree.treeSize() != expectedSize)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    return true;
}

bool testLRRotationAtRootWithLeftSubtree()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 6;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 30, 70, 20, 40, 35

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(50);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(30);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(70);

    Job D('D', 100);
    D.setId(jobId++);
    D.updateVRuntime(20);

    Job E('E', 100);
    E.setId(jobId++);
    E.updateVRuntime(40);

    Job F('F', 100);
    F.setId(jobId++);
    F.updateVRuntime(35);

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);
    tree.insert(&E, 1024);
    tree.insert(&F, 1024);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getJob() != &E)
    {
        return false;
    }

    if (root->getLeft()->getJob() != &B)
    {
        return false;
    }

    if (root->getRight()->getJob() != &A)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getJob() != &D)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getJob() != &F)
    {
        return false;
    }

    if (root->getRight()->getRight()->getJob() != &C)
    {
        return false;
    }

    if (tree.treeSize() != expectedSize)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    return true;
}

bool testLRRotationDeepInTree()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 5;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 60, 50, 70, 40, 45

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(60);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(50);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(70);

    Job D('D', 100);
    D.setId(jobId++);
    D.updateVRuntime(40);

    Job E('E', 100);
    E.setId(jobId++);
    E.updateVRuntime(45);

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);
    tree.insert(&E, 1024);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getJob() != &A)
    {
        return false;
    }

    if (root->getLeft()->getJob() != &E)
    {
        return false;
    }

    if (root->getRight()->getJob() != &C)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getJob() != &D)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getJob() != &B)
    {
        return false;
    }

    if (tree.treeSize() != expectedSize)
    {
        return false;
    }

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    return true;
}

bool testLRRotationAtRoot()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 3;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(50);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(40);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(45);

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getJob() != &C)
    {
        return false;
    }

    if (root->getParent() != nullptr)
    {
        return false;
    }

    if (root->getLeft()->getJob() != &B)
    {
        return false;
    }

    if (root->getRight()->getJob() != &A)
    {
        return false;
    }

    if (tree.treeSize() != expectedSize)
    {
        return false;
    }

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    return true;
}

bool testRRRotationDeepInTreeLeftOfParentWithSubtree()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 9;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 80, 50, 90, 40, 60, 100, 55, 70, 75

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(80);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(50);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(90);

    Job D('D', 100);
    D.setId(jobId++);
    D.updateVRuntime(40);

    Job E('E', 100);
    E.setId(jobId++);
    E.updateVRuntime(60);

    Job F('F', 100);
    F.setId(jobId++);
    F.updateVRuntime(100);

    Job G('G', 100);
    G.setId(jobId++);
    G.updateVRuntime(55);

    Job H('H', 100);
    H.setId(jobId++);
    H.updateVRuntime(70);

    Job I('I', 100);
    I.setId(jobId++);
    I.updateVRuntime(75);

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);
    tree.insert(&E, 1024);
    tree.insert(&F, 1024);
    tree.insert(&G, 1024);
    tree.insert(&H, 1024);
    tree.insert(&I, 1024);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getJob() != &A)
    {
        return false;
    }

    if (root->getLeft()->getJob() != &E)
    {
        return false;
    }

    if (root->getRight()->getJob() != &C)
    {
        return false;
    }

    if (root->getRight()->getRight()->getJob() != &F)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getJob() != &B)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getLeft()->getJob() != &D)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getJob() != &H)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getRight()->getJob() != &I)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getRight()->getJob() != &G)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getRight()->getParent()->getJob() != &B)
    {
        return false;
    }

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    if (tree.treeSize() != expectedSize)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    return true;
}

bool testRRRotationDeepInTreeRightOfParentWithSubtree()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 9;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 40, 60, 30, 55, 70, 65, 80, 90

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(50);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(40);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(60);

    Job D('D', 100);
    D.setId(jobId++);
    D.updateVRuntime(30);

    Job E('E', 100);
    E.setId(jobId++);
    E.updateVRuntime(55);

    Job F('F', 100);
    F.setId(jobId++);
    F.updateVRuntime(70);

    Job G('G', 100);
    G.setId(jobId++);
    G.updateVRuntime(65);

    Job H('H', 100);
    H.setId(jobId++);
    H.updateVRuntime(80);

    Job I('I', 100);
    I.setId(jobId++);
    I.updateVRuntime(90);

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);
    tree.insert(&E, 1024);
    tree.insert(&F, 1024);
    tree.insert(&G, 1024);
    tree.insert(&H, 1024);
    tree.insert(&I, 1024);

    const Node *root = tree.getRoot();

    /*
        ARRANGE
    */

    if (root->getJob() != &A)
    {
        return false;
    }

    if (root->getLeft()->getJob() != &B)
    {
        return false;
    }

    if (root->getRight()->getJob() != &F)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getJob() != &D)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getJob() != &C)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getLeft()->getJob() != &E)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getRight()->getJob() != &G)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getRight()->getParent()->getJob() != &C)
    {
        return false;
    }

    if (root->getRight()->getRight()->getJob() != &H)
    {
        return false;
    }

    if (root->getRight()->getRight()->getRight()->getJob() != &I)
    {
        return false;
    }

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    if (tree.treeSize() != expectedSize)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    return true;
}

bool testLLRotationDeepInTreeRightOfParentWithSubtree()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 9;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 40, 60, 30, 55, 70, 53, 58, 51

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(50);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(40);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(60);

    Job D('D', 100);
    D.setId(jobId++);
    D.updateVRuntime(30);

    Job E('E', 100);
    E.setId(jobId++);
    E.updateVRuntime(55);

    Job F('F', 100);
    F.setId(jobId++);
    F.updateVRuntime(70);

    Job G('G', 100);
    G.setId(jobId++);
    G.updateVRuntime(53);

    Job H('H', 100);
    H.setId(jobId++);
    H.updateVRuntime(58);

    Job I('I', 100);
    I.setId(jobId++);
    I.updateVRuntime(51);

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);
    tree.insert(&E, 1024);
    tree.insert(&F, 1024);
    tree.insert(&G, 1024);
    tree.insert(&H, 1024);
    tree.insert(&I, 1024);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getJob() != &A)
    {
        return false;
    }

    if (root->getLeft()->getJob() != &B)
    {
        return false;
    }

    if (root->getRight()->getJob() != &E)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getJob() != &D)
    {
        return false;
    }

    if (root->getRight()->getRight()->getJob() != &C)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getJob() != &G)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getLeft()->getJob() != &I)
    {
        return false;
    }

    if (root->getRight()->getRight()->getLeft()->getJob() != &H)
    {
        return false;
    }

    if (root->getRight()->getRight()->getLeft()->getParent()->getJob() != &C)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getLeft()->getJob() != &I)
    {
        return false;
    }

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    if (tree.treeSize() != expectedSize)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    return true;
}

bool testLLRotationDeepInTreeLeftOfParentWithSubtree()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 9;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 30, 60, 20, 35, 70, 10, 25, 5

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(50);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(30);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(60);

    Job D('D', 100);
    D.setId(jobId++);
    D.updateVRuntime(20);

    Job E('E', 100);
    E.setId(jobId++);
    E.updateVRuntime(35);

    Job F('F', 100);
    F.setId(jobId++);
    F.updateVRuntime(70);

    Job G('G', 100);
    G.setId(jobId++);
    G.updateVRuntime(10);

    Job H('H', 100);
    H.setId(jobId++);
    H.updateVRuntime(25);

    Job I('I', 100);
    I.setId(jobId++);
    I.updateVRuntime(5);

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);
    tree.insert(&E, 1024);
    tree.insert(&F, 1024);
    tree.insert(&G, 1024);
    tree.insert(&H, 1024);
    tree.insert(&I, 1024);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getJob() != &A)
    {
        std::cout << "1\n";
        return false;
    }

    if (root->getLeft()->getJob() != &D)
    {
        std::cout << "2\n";
        std::cout << root->getLeft()->getvruntime() << "\n";
        return false;
    }

    if (root->getRight()->getJob() != &C)
    {
        std::cout << "3\n";
        return false;
    }

    if (root->getLeft()->getLeft()->getJob() != &G)
    {
        std::cout << "4\n";
        return false;
    }

    if (root->getLeft()->getRight()->getJob() != &B)
    {
        std::cout << "5\n";
        return false;
    }

    if (root->getLeft()->getLeft()->getLeft()->getJob() != &I)
    {
        std::cout << "6\n";
        return false;
    }

    if (root->getLeft()->getRight()->getLeft()->getJob() != &H)
    {
        std::cout << "7\n";
        return false;
    }

    if (root->getLeft()->getRight()->getLeft()->getParent()->getJob() != &B)
    {
        std::cout << "8\n";
        return false;
    }

    if (root->getLeft()->getRight()->getRight()->getJob() != &E)
    {
        std::cout << "9\n";
        return false;
    }

    if (root->getRight()->getRight()->getJob() != &F)
    {
        std::cout << "10\n";
        return false;
    }

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    if (tree.treeSize() != expectedSize)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    return true;
}

bool testRRRotationDeepInTreeLeftOfParent()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 5;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 30, 60, 40, 45

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(50);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(30);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(60);

    Job D('D', 100);
    D.setId(jobId++);
    D.updateVRuntime(40);

    Job E('A', 100);
    E.setId(jobId++);
    E.updateVRuntime(45);

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);
    tree.insert(&E, 1024);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getJob() != &A)
    {
        return false;
    }

    if (root->getRight()->getJob() != &C)
    {
        return false;
    }

    if (root->getLeft()->getJob() != &D)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getJob() != &B)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getJob() != &E)
    {
        return false;
    }

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    if (tree.treeSize() != expectedSize)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    return true;
}

bool testRRRotationDeepInTreeRightOfParent()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 5;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 30, 60, 70, 80

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(50);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(30);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(60);

    Job D('D', 100);
    D.setId(jobId++);
    D.updateVRuntime(70);

    Job E('A', 100);
    E.setId(jobId++);
    E.updateVRuntime(80);

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);
    tree.insert(&E, 1024);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getJob() != &A)
    {
        return false;
    }

    if (root->getLeft()->getJob() != &B)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getJob() != &C)
    {
        return false;
    }

    if (root->getRight()->getRight()->getJob() != &E)
    {
        return false;
    }

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    if (tree.treeSize() != expectedSize)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    return true;
}

bool testLLRotationDeepInTreeRightOfParent()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 5;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 30, 70, 60, 55

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(50);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(30);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(70);

    Job D('D', 100);
    D.setId(jobId++);
    D.updateVRuntime(60);

    Job E('E', 100);
    E.setId(jobId++);
    E.updateVRuntime(55);

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);
    tree.insert(&E, 1024);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getJob() != &A)
    {
        return false;
    }

    if (root->getLeft()->getJob() != &B)
    {
        return false;
    }

    if (root->getRight()->getJob() != &D)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getJob() != &E)
    {
        return false;
    }

    if (root->getRight()->getRight()->getJob() != &C)
    {
        return false;
    }

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    if (tree.treeSize() != expectedSize)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    return true;
}

bool testLLRotationDeepInTreeLeftOfParent()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 8;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 40, 60, 30, 45, 70, 20, 10

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(50);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(40);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(60);

    Job D('D', 100);
    D.setId(jobId++);
    D.updateVRuntime(30);

    Job E('E', 100);
    E.setId(jobId++);
    E.updateVRuntime(45);

    Job F('F', 100);
    F.setId(jobId++);
    F.updateVRuntime(70);

    Job G('G', 100);
    G.setId(jobId++);
    G.updateVRuntime(20);

    Job H('H', 100);
    H.setId(jobId++);
    H.updateVRuntime(10);

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);
    tree.insert(&E, 1024);
    tree.insert(&F, 1024);
    tree.insert(&G, 1024);
    tree.insert(&H, 1024);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getJob() != &A)
    {
        std::cout << "1\n";
        return false;
    }

    if (root->getLeft()->getJob() != &B)
    {
        std::cout << "2\n";
        return false;
    }

    if (root->getRight()->getJob() != &C)
    {
        std::cout << "3\n";
        return false;
    }

    if (root->getLeft()->getLeft()->getJob() != &G)
    {
        std::cout << "4\n";
        return false;
    }

    if (root->getRight()->getRight()->getJob() != &F)
    {
        std::cout << "5\n";
        return false;
    }

    if (root->getLeft()->getRight()->getJob() != &E)
    {
        std::cout << "6\n";
        return false;
    }

    if (root->getLeft()->getLeft()->getLeft()->getJob() != &H)
    {
        std::cout << "7\n";
        return false;
    }

    if (root->getLeft()->getLeft()->getRight()->getJob() != &D)
    {
        std::cout << "8\n";
        return false;
    }

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    if (tree.treeSize() != expectedSize)
    {
        return false;
    }

    return true;
}

bool testLLRotationAtRoot()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 3;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(30);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(20);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(10);

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getJob() != &B)
    {
        return false;
    }

    if (root->getLeft()->getJob() != &C)
    {
        return false;
    }

    if (root->getRight()->getJob() != &A)
    {
        return false;
    }

    if (tree.treeSize() != expectedSize)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    return true;
}

bool testRRRotationAtRoot()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 3;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(10);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(20);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(30);

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getJob() != &B)
    {
        return false;
    }

    if (root->getLeft()->getJob() != &A)
    {
        return false;
    }

    if (root->getRight()->getJob() != &C)
    {
        return false;
    }

    if (tree.treeSize() != expectedSize)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    return true;
}

bool testLLRotationAtRootWithSubtree()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 6;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 30, 70, 20, 40, 10

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(50);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(30);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(70);

    Job D('D', 100);
    D.setId(jobId++);
    D.updateVRuntime(20);

    Job E('E', 100);
    E.setId(jobId++);
    E.updateVRuntime(40);

    Job F('F', 100);
    F.setId(jobId++);
    F.updateVRuntime(10);

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);
    tree.insert(&E, 1024);
    tree.insert(&F, 1024);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getJob() != &B)
    {
        return false;
    }

    if (root->getLeft()->getJob() != &D)
    {
        return false;
    }

    if (root->getRight()->getJob() != &A)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getJob() != &F)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getJob() != &E)
    {
        return false;
    }

    if (root->getRight()->getRight()->getJob() != &C)
    {
        return false;
    }

    if (tree.treeSize() != expectedSize)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    return true;
}

bool testRRRotationAtRootWithSubtree()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 6;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 40, 70, 60, 80, 90

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(50);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(40);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(70);

    Job D('D', 100);
    D.setId(jobId++);
    D.updateVRuntime(60);

    Job E('E', 100);
    E.setId(jobId++);
    E.updateVRuntime(80);

    Job F('F', 100);
    F.setId(jobId++);
    F.updateVRuntime(90);

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);
    tree.insert(&E, 1024);
    tree.insert(&F, 1024);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getJob() != &C)
    {
        return false;
    }

    if (root->getLeft()->getJob() != &A)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getJob() != &B)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getJob() != &D)
    {
        return false;
    }

    if (root->getRight()->getJob() != &E)
    {
        return false;
    }

    if (root->getRight()->getRight()->getJob() != &F)
    {
        return false;
    }

    if (tree.treeSize() != expectedSize)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    return true;
}

/*
    Insertion Tests
*/

bool testInsertIntoEmptyTree()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 1;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    Job A('A', 100);
    A.setId(jobId);
    A.updateVRuntime(10);

    /*
        ACT
    */

    tree.insert(&A, 1024);

    /*
        ASSERT
    */

    if (tree.getRoot()->getJob() != &A)
    {
        return false;
    }

    if (tree.treeSize() != expectedSize)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    return true;
}

bool testInsertLeftChild()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 2;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(10);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(5);

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getJob() != &A)
    {
        return false;
    }

    if (root->getLeft()->getJob() != &B)
    {
        return false;
    }

    if (tree.treeSize() != expectedSize)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    return true;
}

bool testInsertRightChild()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 2;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(10);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(20);

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getJob() != &A)
    {
        return false;
    }

    if (root->getRight()->getJob() != &B)
    {
        return false;
    }

    if (tree.treeSize() != expectedSize)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    return true;
}

bool testInsertDuplicateVruntime()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 5;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    Job A('A', 100);
    A.setId(jobId++);

    Job B('B', 100);
    B.setId(jobId++);

    Job C('C', 100);
    C.setId(jobId++);

    Job D('D', 100);
    D.setId(jobId++);

    Job E('E', 100);
    E.setId(jobId++);

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);
    tree.insert(&E, 1024);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getJob() != &B)
    {
        return false;
    }

    if (root->getLeft()->getJob() != &A)
    {
        return false;
    }

    if (root->getRight()->getJob() != &D)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getJob() != &C)
    {
        return false;
    }

    if (root->getRight()->getRight()->getJob() != &E)
    {
        return false;
    }

    if (tree.treeSize() != expectedSize)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    return true;
}

bool testInsertMaintainsParentPointers()
{
    unsigned int jobId = 1;

    BST tree;

    /*
        T1 START
    */

    // 50, 40, 60

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(50);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(40);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(60);

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    /*
        T1 END
    */

    /*
        T2 START
    */

    // 30, 20

    Job D('D', 100);
    D.setId(jobId++);
    D.updateVRuntime(30);

    Job E('E', 100);
    E.setId(jobId++);
    E.updateVRuntime(20);

    tree.insert(&D, 1024);
    tree.insert(&E, 1024);

    result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    /*
        T2 END
    */

    /*
        T3 START
    */

    // 70, 80

    Job F('F', 100);
    F.setId(jobId++);
    F.updateVRuntime(70);

    Job G('G', 100);
    G.setId(jobId++);
    G.updateVRuntime(80);

    tree.insert(&F, 1024);
    tree.insert(&G, 1024);

    result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    /*
        T3 END
    */

    /*
        T4 START
    */

    // 10, 25, 5

    Job H('H', 100);
    H.setId(jobId++);
    H.updateVRuntime(10);

    Job I('I', 100);
    I.setId(jobId++);
    I.updateVRuntime(25);

    Job J('J', 100);
    J.setId(jobId++);
    J.updateVRuntime(5);

    tree.insert(&H, 1024);
    tree.insert(&I, 1024);
    tree.insert(&J, 1024);

    result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    /*
        T4 END
    */

    /*
        T5 START
    */

    // 75, 90, 100

    Job K('K', 100);
    K.setId(jobId++);
    K.updateVRuntime(75);

    Job L('L', 100);
    L.setId(jobId++);
    L.updateVRuntime(90);

    Job M('M', 100);
    M.setId(jobId++);
    M.updateVRuntime(100);

    tree.insert(&K, 1024);
    tree.insert(&L, 1024);
    tree.insert(&M, 1024);

    result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    /*
        T5 END
    */

    /*
        T6 START
    */

    Job N('N', 100);
    N.setId(jobId++);
    N.updateVRuntime(95);

    tree.insert(&N, 1024);

    result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    /*
        T6 END
    */

    /*
        T7 START
    */

    Job O('O', 100);
    O.setId(jobId++);
    O.updateVRuntime(6);

    tree.insert(&O, 1024);

    result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    /*
        T7 END
    */

    return true;
}

bool testInsertMaintainsAVLBalance()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;

    BST tree;

    // 50, 40, 60, 30, 20, 70, 80, 10, 25, 5, 75, 90, 100

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(50);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(40);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(60);

    Job D('D', 100);
    D.setId(jobId++);
    D.updateVRuntime(30);

    Job E('E', 100);
    E.setId(jobId++);
    E.updateVRuntime(20);

    Job F('F', 100);
    F.setId(jobId++);
    F.updateVRuntime(70);

    Job G('G', 100);
    G.setId(jobId++);
    G.updateVRuntime(80);

    Job H('H', 100);
    H.setId(jobId++);
    H.updateVRuntime(10);

    Job I('I', 100);
    I.setId(jobId++);
    I.updateVRuntime(25);

    Job J('J', 100);
    J.setId(jobId++);
    J.updateVRuntime(5);

    Job K('K', 100);
    K.setId(jobId++);
    K.updateVRuntime(75);

    Job L('L', 100);
    L.setId(jobId++);
    L.updateVRuntime(90);

    Job M('M', 100);
    M.setId(jobId++);
    M.updateVRuntime(100);

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);
    tree.insert(&E, 1024);
    tree.insert(&F, 1024);
    tree.insert(&G, 1024);
    tree.insert(&H, 1024);
    tree.insert(&I, 1024);
    tree.insert(&J, 1024);
    tree.insert(&K, 1024);
    tree.insert(&L, 1024);
    tree.insert(&M, 1024);

    /*
        ASSERT
    */

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    return true;
}

/*
    Stress Tests
*/

bool testInsertLargeNumberOfNodesRandomVruntime()
{
    /*
        ARRANGE
    */

    size_t numberOfJobs = 1000;
    unsigned int expectedWeight = numberOfJobs * 1024;

    BST tree;

    auto jobs = generate(numberOfJobs);

    /*
        ACT
    */

    for (auto &job : jobs)
    {
        tree.insert(&job, 1024);
    }

    /*
        ASSERT
    */

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    if (tree.treeSize() != numberOfJobs)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    return true;
}

bool testInsertLargeNumberOfNodesSameVruntime()
{
    /*
        ARRANGE
    */

    size_t numberOfJobs = 1000;
    unsigned int expectedWeight = numberOfJobs * 1024;

    BST tree;

    auto jobs = generate(numberOfJobs, false);

    /*
        ACT
    */

    for (auto &job : jobs)
    {
        tree.insert(&job, 1024);
    }

    /*
        ASSERT
    */

    auto result = ValidateTree::isValid(tree);

    if (!result.isBalanced)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    if (tree.treeSize() != numberOfJobs)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    return true;
}