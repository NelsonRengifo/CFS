#include "../include/removeSuite.h"
#include "../include/jobGenerator.h"
#include "../include/validateTree.h"
#include "../include/shuffle.h"

/*
    Subtree Tests
*/

bool testDeleteNodeSuccessorDeepLeftHasChild()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 11;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 40, 60, 30, 45, 35, 55, 70, 35, 52, 65, 80, 68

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
    F.updateVRuntime(55);

    Job G('G', 100);
    G.setId(jobId++);
    G.updateVRuntime(70);

    Job H('H', 100);
    H.setId(jobId++);
    H.updateVRuntime(35);

    Job I('I', 100);
    I.setId(jobId++);
    I.updateVRuntime(52);

    Job J('J', 100);
    J.setId(jobId++);
    J.updateVRuntime(65);

    Job K('K', 100);
    K.setId(jobId++);
    K.updateVRuntime(80);

    Job L('L', 100);
    L.setId(jobId++);
    L.updateVRuntime(68);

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

    tree.remove(&C);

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

    if (root->getRight()->getJob() != &J)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getJob() != &D)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getJob() != &E)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getJob() != &F)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getLeft()->getJob() != &I)
    {
        return false;
    }

    if (root->getRight()->getRight()->getJob() != &G)
    {
        return false;
    }

    if (root->getRight()->getRight()->getLeft()->getJob() != &L)
    {
        return false;
    }

    if (root->getRight()->getRight()->getRight()->getJob() != &K)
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

bool testDeleteNodeSuccessorDeepLeftNoChild()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 11;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 40, 70, 30, 45, 60, 80, 20, 43, 46, 90, 47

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
    D.updateVRuntime(30);

    Job E('E', 100);
    E.setId(jobId++);
    E.updateVRuntime(45);

    Job F('F', 100);
    F.setId(jobId++);
    F.updateVRuntime(60);

    Job G('G', 100);
    G.setId(jobId++);
    G.updateVRuntime(80);

    Job H('H', 100);
    H.setId(jobId++);
    H.updateVRuntime(20);

    Job I('I', 100);
    I.setId(jobId++);
    I.updateVRuntime(43);

    Job J('J', 100);
    J.setId(jobId++);
    J.updateVRuntime(46);

    Job K('K', 100);
    K.setId(jobId++);
    K.updateVRuntime(90);

    Job L('L', 100);
    L.setId(jobId++);
    L.updateVRuntime(47);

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

    tree.remove(&B);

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

    if (root->getLeft()->getRight()->getJob() != &J) // BUG HERE
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getLeft()->getJob() != &H)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getLeft()->getJob() != &E)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getRight()->getJob() != &L)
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

    if (root->getRight()->getRight()->getRight()->getJob() != &K)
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

bool testDeleteNodeSuccessorImmediateRightTriggersRRAtRoot()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 10;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 30, 60, 20, 40, 55, 52, 70, 65, 80, 90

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
    E.updateVRuntime(40);

    Job F('F', 100);
    F.setId(jobId++);
    F.updateVRuntime(55);

    Job G('G', 100);
    G.setId(jobId++);
    G.updateVRuntime(70);

    Job H('H', 100);
    H.setId(jobId++);
    H.updateVRuntime(52);

    Job I('I', 100);
    I.setId(jobId++);
    I.updateVRuntime(65);

    Job J('J', 100);
    J.setId(jobId++);
    J.updateVRuntime(80);

    Job K('K', 100);
    K.setId(jobId++);
    K.updateVRuntime(90);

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

    tree.remove(&B);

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

    if (root->getRight()->getJob() != &G)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getJob() != &E)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getLeft()->getJob() != &H)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getJob() != &I)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getJob() != &F)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getLeft()->getJob() != &D)
    {
        return false;
    }

    if (root->getRight()->getRight()->getRight()->getJob() != &K)
    {
        return false;
    }

    if (root->getRight()->getRight()->getJob() != &J)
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

bool testDeleteNodeSuccessorImmediateRightTriggersLLAtRoot()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 11;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 40, 60, 30, 45, 55, 70, 20, 35, 48, 80, 10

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
    F.updateVRuntime(55);

    Job G('G', 100);
    G.setId(jobId++);
    G.updateVRuntime(70);

    Job H('H', 100);
    H.setId(jobId++);
    H.updateVRuntime(20);

    Job I('I', 100);
    I.setId(jobId++);
    I.updateVRuntime(35);

    Job J('J', 100);
    J.setId(jobId++);
    J.updateVRuntime(48);

    Job K('K', 100);
    K.setId(jobId++);
    K.updateVRuntime(80);

    Job L('L', 100);
    L.setId(jobId++);
    L.updateVRuntime(10);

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

    tree.remove(&C);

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

    if (root->getLeft()->getLeft()->getJob() != &H)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getJob() != &E)
    {
        return false;
    }

    if (root->getRight()->getRight()->getJob() != &G)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getJob() != &I)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getLeft()->getJob() != &L)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getRight()->getJob() != &J)
    {
        return false;
    }

    if (root->getRight()->getRight()->getLeft()->getJob() != &F)
    {
        return false;
    }

    if (root->getRight()->getRight()->getRight()->getJob() != &K)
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

bool testDeleteNodeSuccessorImmediateRight()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 6;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 40, 60, 30, 55, 70, 80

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
    G.updateVRuntime(80);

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

    tree.remove(&C);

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

    if (root->getLeft()->getLeft()->getJob() != &D)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getJob() != &E)
    {
        return false;
    }

    if (root->getRight()->getRight()->getJob() != &G)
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

bool testDeleteNodeWithOneChildTriggersRLRotation()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 11;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 40, 60, 30, 45, 55, 70, 20, 52, 65, 80, 63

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
    F.updateVRuntime(55);

    Job G('G', 100);
    G.setId(jobId++);
    G.updateVRuntime(70);

    Job H('H', 100);
    H.setId(jobId++);
    H.updateVRuntime(20);

    Job I('I', 100);
    I.setId(jobId++);
    I.updateVRuntime(52);

    Job J('J', 100);
    J.setId(jobId++);
    J.updateVRuntime(65);

    Job K('K', 100);
    K.setId(jobId++);
    K.updateVRuntime(80);

    Job L('L', 100);
    L.setId(jobId++);
    L.updateVRuntime(63);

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

    tree.remove(&F);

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

    if (root->getRight()->getJob() != &J)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getJob() != &D)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getJob() != &E)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getLeft()->getJob() != &H)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getJob() != &C)
    {
        return false;
    }

    if (root->getRight()->getRight()->getJob() != &G)
    {
        return false;
    }

    if (root->getRight()->getRight()->getRight()->getJob() != &K)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getLeft()->getJob() != &I)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getRight()->getJob() != &L)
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

bool testDeleteNodeWithOneChildTriggersLRRotation()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 11;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 40, 60, 35, 45, 55, 70, 20, 38, 49, 80, 39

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
    D.updateVRuntime(35);

    Job E('E', 100);
    E.setId(jobId++);
    E.updateVRuntime(45);

    Job F('F', 100);
    F.setId(jobId++);
    F.updateVRuntime(55);

    Job G('G', 100);
    G.setId(jobId++);
    G.updateVRuntime(70);

    Job H('H', 100);
    H.setId(jobId++);
    H.updateVRuntime(20);

    Job I('I', 100);
    I.setId(jobId++);
    I.updateVRuntime(38);

    Job J('J', 100);
    J.setId(jobId++);
    J.updateVRuntime(49);

    Job K('K', 100);
    K.setId(jobId++);
    K.updateVRuntime(80);

    Job L('L', 100);
    L.setId(jobId++);
    L.updateVRuntime(39);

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

    tree.remove(&E);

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

    if (root->getLeft()->getRight()->getLeft()->getJob() != &L)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getRight()->getJob() != &J)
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

    if (root->getRight()->getRight()->getRight()->getJob() != &K)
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

bool testDeleteNodeWithOneChildTriggersRRRotation()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 11;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 40, 60, 30, 45, 55, 70, 20, 53, 65, 80, 90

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
    F.updateVRuntime(55);

    Job G('G', 100);
    G.setId(jobId++);
    G.updateVRuntime(70);

    Job H('H', 100);
    H.setId(jobId++);
    H.updateVRuntime(20);

    Job I('I', 100);
    I.setId(jobId++);
    I.updateVRuntime(53);

    Job J('J', 100);
    J.setId(jobId++);
    J.updateVRuntime(65);

    Job K('K', 100);
    K.setId(jobId++);
    K.updateVRuntime(80);

    Job L('L', 100);
    L.setId(jobId++);
    L.updateVRuntime(90);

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

    tree.remove(&F);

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

    if (root->getRight()->getJob() != &G)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getJob() != &D)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getJob() != &E)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getLeft()->getJob() != &H)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getJob() != &C)
    {
        return false;
    }

    if (root->getRight()->getRight()->getJob() != &K)
    {
        return false;
    }

    if (root->getRight()->getRight()->getRight()->getJob() != &L)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getLeft()->getJob() != &I)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getRight()->getJob() != &J)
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

bool testDeleteNodeWithOneChildTriggersLLRotation()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 11;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 40, 60, 30, 45, 55, 70, 20, 35, 46, 80, 10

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
    F.updateVRuntime(55);

    Job G('G', 100);
    G.setId(jobId++);
    G.updateVRuntime(70);

    Job H('H', 100);
    H.setId(jobId++);
    H.updateVRuntime(20);

    Job I('I', 100);
    I.setId(jobId++);
    I.updateVRuntime(35);

    Job J('J', 100);
    J.setId(jobId++);
    J.updateVRuntime(46);

    Job K('K', 100);
    K.setId(jobId++);
    K.updateVRuntime(80);

    Job L('L', 100);
    L.setId(jobId++);
    L.updateVRuntime(10);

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

    tree.remove(&E);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getJob() != &A)
    {
        return false;
    }

    if (root->getLeft()->getJob() != &D)
    {
        return false;
    }

    if (root->getRight()->getJob() != &C)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getJob() != &H)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getLeft()->getJob() != &L)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getJob() != &B)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getLeft()->getJob() != &I)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getRight()->getJob() != &J)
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

    if (root->getRight()->getRight()->getRight()->getJob() != &K)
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

bool testDeleteNodeWithOneChildTriggersRLRotationAtRoot()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 6;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 40, 60, 30, 55, 70, 58

    Job root('r', 100);
    root.setId(jobId++);
    root.updateVRuntime(50);

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(40);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(60);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(30);

    Job D('D', 100);
    D.setId(jobId++);
    D.updateVRuntime(55);

    Job E('E', 100);
    E.setId(jobId++);
    E.updateVRuntime(70);

    Job F('F', 100);
    F.setId(jobId++);
    F.updateVRuntime(58);

    /*
        ACT
    */

    tree.insert(&root, 1024);
    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);
    tree.insert(&E, 1024);
    tree.insert(&F, 1024);

    tree.remove(&A);

    const Node *newRoot = tree.getRoot();

    /*
        ASSERT
    */

    if (newRoot->getJob() != &D)
    {
        return false;
    }

    if (newRoot->getLeft()->getJob() != &root)
    {
        return false;
    }

    if (newRoot->getRight()->getJob() != &B)
    {
        return false;
    }

    if (newRoot->getLeft()->getLeft()->getJob() != &C)
    {
        return false;
    }

    if (newRoot->getRight()->getRight()->getJob() != &E)
    {
        return false;
    }

    if (newRoot->getRight()->getLeft()->getJob() != &F)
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

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    return true;
}

bool testDeleteNodeWithOneChildTriggersLRRotationAtRoot()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 6;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 40, 60, 30, 48, 70, 45

    Job root('r', 100);
    root.setId(jobId++);
    root.updateVRuntime(50);

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(40);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(60);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(30);

    Job D('D', 100);
    D.setId(jobId++);
    D.updateVRuntime(48);

    Job E('E', 100);
    E.setId(jobId++);
    E.updateVRuntime(70);

    Job F('F', 100);
    F.setId(jobId++);
    F.updateVRuntime(45);

    /*
        ACT
    */

    tree.insert(&root, 1024);
    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);
    tree.insert(&E, 1024);
    tree.insert(&F, 1024);

    tree.remove(&B);

    const Node *newRoot = tree.getRoot();

    /*
        ASSERT
    */

    if (newRoot->getJob() != &D)
    {
        return false;
    }

    if (newRoot->getLeft()->getJob() != &A)
    {
        return false;
    }

    if (newRoot->getRight()->getJob() != &root)
    {
        return false;
    }

    if (newRoot->getLeft()->getLeft()->getJob() != &C)
    {
        return false;
    }

    if (newRoot->getRight()->getRight()->getJob() != &E)
    {
        return false;
    }

    if (newRoot->getLeft()->getRight()->getJob() != &F)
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

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    return true;
}

bool testDeleteNodeRightOfParentWithOneChildTriggersLLRotationAtRoot()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 7;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 40, 60, 30, 55, 70, 52, 80

    Job root('r', 100);
    root.setId(jobId++);
    root.updateVRuntime(50);

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(40);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(60);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(30);

    Job D('D', 100);
    D.setId(jobId++);
    D.updateVRuntime(55);

    Job E('E', 100);
    E.setId(jobId++);
    E.updateVRuntime(70);

    Job F('F', 100);
    F.setId(jobId++);
    F.updateVRuntime(52);

    Job G('G', 100);
    G.setId(jobId++);
    G.updateVRuntime(80);

    /*
        ACT
    */

    tree.insert(&root, 1024);
    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);
    tree.insert(&E, 1024);
    tree.insert(&F, 1024);
    tree.insert(&G, 1024);

    tree.remove(&A);

    const Node *newRoot = tree.getRoot();

    /*
        ASSERT
    */

    if (newRoot->getJob() != &B)
    {
        return false;
    }

    if (newRoot->getLeft()->getJob() != &root)
    {
        return false;
    }

    if (newRoot->getRight()->getJob() != &E)
    {
        return false;
    }

    if (newRoot->getLeft()->getLeft()->getJob() != &C)
    {
        return false;
    }

    if (newRoot->getRight()->getRight()->getJob() != &G)
    {
        return false;
    }

    if (newRoot->getLeft()->getRight()->getJob() != &D)
    {
        return false;
    }

    if (newRoot->getLeft()->getRight()->getLeft()->getJob() != &F)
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

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    return true;
}

bool testDeleteNodeLeftOfParentWithOneChildTriggersLLRotationAtRoot()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 7;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 40, 60, 30, 45, 70, 20, 48

    Job root('r', 100);
    root.setId(jobId++);
    root.updateVRuntime(50);

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(40);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(60);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(30);

    Job D('D', 100);
    D.setId(jobId++);
    D.updateVRuntime(45);

    Job E('E', 100);
    E.setId(jobId++);
    E.updateVRuntime(70);

    Job F('F', 100);
    F.setId(jobId++);
    F.updateVRuntime(20);

    Job G('G', 100);
    G.setId(jobId++);
    G.updateVRuntime(48);

    /*
        ACT
    */

    tree.insert(&root, 1024);
    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);
    tree.insert(&E, 1024);
    tree.insert(&F, 1024);
    tree.insert(&G, 1024);

    tree.remove(&B);

    const Node *newRoot = tree.getRoot();

    /*
        ASSERT
    */

    if (newRoot->getJob() != &A)
    {
        return false;
    }

    if (newRoot->getLeft()->getJob() != &C)
    {
        return false;
    }

    if (newRoot->getRight()->getJob() != &root)
    {
        return false;
    }

    if (newRoot->getLeft()->getLeft()->getJob() != &F)
    {
        return false;
    }

    if (newRoot->getRight()->getLeft()->getJob() != &D)
    {
        return false;
    }

    if (newRoot->getRight()->getRight()->getJob() != &E)
    {
        return false;
    }

    if (newRoot->getRight()->getLeft()->getRight()->getJob() != &G)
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

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    return true;
}

bool testDeleteNodeRightOfParentWithOneChild()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 3;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 40, 60, 55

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
    D.updateVRuntime(55);

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);

    tree.remove(&C);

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

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    return true;
}

bool testDeleteNodeLeftOfParentWithOneChild()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 3;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 40, 60, 30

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

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);

    tree.remove(&B);

    const Node *root = tree.getRoot();
    /*
        ASSERT
    */

    if (root->getJob() != &A)
    {
        return false;
    }

    if (root->getLeft()->getJob() != &D)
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

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    return true;
}

bool testDeleteLeafNode()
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
    A.updateVRuntime(50);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(40);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(60);

    /*
        ACT
    */

    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);

    tree.remove(&C);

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

bool testDeleteLeafTriggersLLRotationAtRoot()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 3;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 40, 60, 70

    Job root('r', 100);
    root.setId(jobId++);
    root.updateVRuntime(50);

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(40);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(60);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(70);

    /*
        ACT
    */

    tree.insert(&root, 1024);
    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);

    tree.remove(&A);

    const Node *newRoot = tree.getRoot();

    /*
        ASSERT
    */

    if (newRoot->getJob() != &B)
    {
        return false;
    }

    if (newRoot->getLeft()->getJob() != &root)
    {
        return false;
    }

    if (newRoot->getRight()->getJob() != &C)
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

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    return true;
}

bool testDeleteLeafTriggersRRRotationAtRoot()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 3;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 40, 60, 30

    Job root('r', 100);
    root.setId(jobId++);
    root.updateVRuntime(50);

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(40);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(60);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(30);

    /*
        ACT
    */

    tree.insert(&root, 1024);
    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);

    tree.remove(&B);

    const Node *newRoot = tree.getRoot();

    /*
        ASSERT
    */

    if (newRoot->getJob() != &A)
    {
        return false;
    }

    if (newRoot->getLeft()->getJob() != &C)
    {
        return false;
    }

    if (newRoot->getRight()->getJob() != &root)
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

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    return true;
}

bool testDeleteLeafNodeTriggersLLRotationOnParent()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 6;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 40, 60, 30, 55, 70, 80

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
    G.updateVRuntime(80);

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

    tree.remove(&E);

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

    if (root->getLeft()->getLeft()->getJob() != &D)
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

    if (root->getRight()->getRight()->getJob() != &G)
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

bool testDeleteLeafNodeTriggersLRRotationOnParent()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 6;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 40, 60, 30, 45, 70, 35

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
    G.updateVRuntime(35);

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

    tree.remove(&E);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getJob() != &A)
    {
        return false;
    }

    if (root->getLeft()->getJob() != &G)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getJob() != &D)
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

    if (root->getLeft()->getRight()->getJob() != &B)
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

bool testDeleteLeafNodeTriggersRRRotationOnParent()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 6;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 40, 60, 30, 45, 70, 20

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

    tree.remove(&E);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getJob() != &A)
    {
        return false;
    }

    if (root->getLeft()->getJob() != &D)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getJob() != &G)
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

    if (root->getLeft()->getRight()->getJob() != &B)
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

bool testDeleteLeafNodeTriggersRLRotationOnParent()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 6;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 40, 60, 30, 55, 70, 65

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

    tree.remove(&E);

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

    if (root->getLeft()->getLeft()->getJob() != &D)
    {
        return false;
    }

    if (root->getRight()->getJob() != &G)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getJob() != &C)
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
    Root Tests
*/

bool testDeleteRootSuccessorParentBecomesUnbalanced()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 6;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 40, 60, 30, 55, 70, 80

    Job root('r', 100);
    root.setId(jobId++);
    root.updateVRuntime(50);

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(40);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(60);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(30);

    Job D('D', 100);
    D.setId(jobId++);
    D.updateVRuntime(55);

    Job E('E', 100);
    E.setId(jobId++);
    E.updateVRuntime(70);

    Job F('F', 100);
    F.setId(jobId++);
    F.updateVRuntime(80);

    /*
        ACT
    */

    tree.insert(&root, 1024);
    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);
    tree.insert(&E, 1024);
    tree.insert(&F, 1024);

    tree.remove(&root);

    /*
        ASSERT
    */

    const Node *newRoot = tree.getRoot();

    if (newRoot->getJob() != &D)
    {
        return false;
    }

    if (newRoot->getLeft()->getJob() != &A)
    {
        return false;
    }

    if (newRoot->getRight()->getJob() != &E)
    {
        return false;
    }

    if (newRoot->getLeft()->getLeft()->getJob() != &C)
    {
        return false;
    }

    if (newRoot->getRight()->getLeft()->getJob() != &B)
    {
        return false;
    }

    if (newRoot->getRight()->getRight()->getJob() != &F)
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

bool testDeleteRootImmediateRightSuccessorBecomesUnbalanced()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 3;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 40, 60, 30

    Job root('r', 100);
    root.setId(jobId++);
    root.updateVRuntime(50);

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(40);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(60);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(30);

    /*
        ACT
    */

    tree.insert(&root, 1024);
    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);

    tree.remove(&root);

    /*
        ASSERT
    */

    const Node *newRoot = tree.getRoot();

    if (newRoot->getJob() != &A)
    {
        return false;
    }

    if (newRoot->getLeft()->getJob() != &C)
    {
        return false;
    }

    if (newRoot->getRight()->getJob() != &B)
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

bool testDeleteRootDeepSuccessorWithRightChild()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 11;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 40, 60, 30, 45, 58, 70, 25, 56, 59, 80, 57

    Job root('r', 100);
    root.setId(jobId++);
    root.updateVRuntime(50);

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(40);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(60);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(30);

    Job D('D', 100);
    D.setId(jobId++);
    D.updateVRuntime(45);

    Job E('E', 100);
    E.setId(jobId++);
    E.updateVRuntime(58);

    Job F('F', 100);
    F.setId(jobId++);
    F.updateVRuntime(70);

    Job G('G', 100);
    G.setId(jobId++);
    G.updateVRuntime(25);

    Job H('H', 100);
    H.setId(jobId++);
    H.updateVRuntime(56);

    Job I('I', 100);
    I.setId(jobId++);
    I.updateVRuntime(59);

    Job J('J', 100);
    J.setId(jobId++);
    J.updateVRuntime(80);

    Job K('K', 100);
    K.setId(jobId++);
    K.updateVRuntime(57);

    /*
        ACT
    */

    tree.insert(&root, 1024);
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

    tree.remove(&root);

    /*
        ASSERT
    */

    const Node *newRoot = tree.getRoot();

    if (newRoot->getJob() != &H)
    {
        return false;
    }

    if (newRoot->getLeft()->getJob() != &A)
    {
        return false;
    }

    if (newRoot->getLeft()->getLeft()->getJob() != &C)
    {
        return false;
    }

    if (newRoot->getLeft()->getRight()->getJob() != &D)
    {
        return false;
    }

    if (newRoot->getLeft()->getLeft()->getLeft()->getJob() != &G)
    {
        return false;
    }

    if (newRoot->getRight()->getJob() != &B)
    {
        return false;
    }

    if (newRoot->getRight()->getLeft()->getJob() != &E)
    {
        return false;
    }

    if (newRoot->getRight()->getRight()->getJob() != &F)
    {
        return false;
    }

    if (newRoot->getRight()->getLeft()->getRight()->getJob() != &I)
    {
        return false;
    }

    if (newRoot->getRight()->getLeft()->getLeft()->getJob() != &K)
    {
        return false;
    }

    if (newRoot->getRight()->getRight()->getRight()->getJob() != &J)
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

bool testDeleteRootDeepSuccessorWithNoChild()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 7;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 40, 60, 30, 58, 70, 57, 59

    Job root('r', 100);
    root.setId(jobId++);
    root.updateVRuntime(50);

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(40);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(60);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(30);

    Job D('D', 100);
    D.setId(jobId++);
    D.updateVRuntime(58);

    Job E('E', 100);
    E.setId(jobId++);
    E.updateVRuntime(70);

    Job F('F', 100);
    F.setId(jobId++);
    F.updateVRuntime(57);

    Job G('G', 100);
    G.setId(jobId++);
    G.updateVRuntime(59);

    /*
        ACT
    */

    tree.insert(&root, 1024);
    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);
    tree.insert(&E, 1024);
    tree.insert(&F, 1024);
    tree.insert(&G, 1024);

    tree.remove(&root);

    /*
        ASSERT
    */

    const Node *newRoot = tree.getRoot();

    if (newRoot->getJob() != &F)
    {
        return false;
    }

    if (newRoot->getLeft()->getJob() != &A)
    {
        return false;
    }

    if (newRoot->getLeft()->getLeft()->getJob() != &C)
    {
        return false;
    }

    if (newRoot->getRight()->getJob() != &B)
    {
        return false;
    }

    if (newRoot->getRight()->getLeft()->getJob() != &D)
    {
        return false;
    }

    if (newRoot->getRight()->getRight()->getJob() != &E)
    {
        return false;
    }

    if (newRoot->getRight()->getLeft()->getRight()->getJob() != &G)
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

bool testDeleteRootImmediateRightSuccessorWithSubtree()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 6;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    // 50, 40, 60, 45, 70, 65, 80

    Job root('r', 100);
    root.setId(jobId++);
    root.updateVRuntime(50);

    Job A('A', 100);
    A.setId(jobId++);
    A.updateVRuntime(40);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(60);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(45);

    Job D('D', 100);
    D.setId(jobId++);
    D.updateVRuntime(70);

    Job E('E', 100);
    E.setId(jobId++);
    E.updateVRuntime(65);

    Job F('F', 100);
    F.setId(jobId++);
    F.updateVRuntime(80);

    /*
        ACT
    */

    tree.insert(&root, 1024);
    tree.insert(&A, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.insert(&D, 1024);
    tree.insert(&E, 1024);
    tree.insert(&F, 1024);

    tree.remove(&root);

    /*
        ASSERT
    */

    const Node *newRoot = tree.getRoot();

    if (newRoot->getJob() != &B)
    {
        return false;
    }

    if (newRoot->getLeft()->getJob() != &A)
    {
        return false;
    }

    if (newRoot->getLeft()->getRight()->getJob() != &C)
    {
        return false;
    }

    if (newRoot->getRight()->getJob() != &D)
    {
        return false;
    }

    if (newRoot->getRight()->getLeft()->getJob() != &E)
    {
        return false;
    }

    if (newRoot->getRight()->getRight()->getJob() != &F)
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

bool testDeleteEmptyTree()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 0;
    unsigned int expectedWeight = 0;

    BST tree;

    Job root('r', 100);
    root.setId(jobId++);
    root.updateVRuntime(50);

    /*
        ACT
    */

    tree.remove(&root);

    /*
        ASSERT
    */

    if (tree.getRoot() != nullptr)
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

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    return true;
}

bool testDeleteRootWithNoChildren()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 0;
    unsigned int expectedWeight = 0;

    BST tree;

    Job root('r', 100);
    root.setId(jobId++);
    root.updateVRuntime(50);

    /*
        ACT
    */

    tree.insert(&root, 1024);
    tree.remove(&root);

    /*
        ASSERT
    */

    if (tree.getRoot() != nullptr)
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

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    return true;
}

bool testDeleteRootWithRightChild()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 1;
    unsigned int expectedWeight = 1024;

    BST tree;

    Job root('r', 100);
    root.setId(jobId++);
    root.updateVRuntime(50);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(60);

    /*
        ACT
    */

    tree.insert(&root, 1024);
    tree.insert(&B, 1024);
    tree.remove(&root);

    /*
        ASSERT
    */

    if (tree.getRoot()->getJob() != &B)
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

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    return true;
}

bool testDeleteRootWithLeftChild()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 1;
    unsigned int expectedWeight = 1024;

    BST tree;

    Job root('r', 100);
    root.setId(jobId++);
    root.updateVRuntime(50);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(40);

    /*
        ACT
    */

    tree.insert(&root, 1024);
    tree.insert(&B, 1024);
    tree.remove(&root);

    /*
        ASSERT
    */

    if (tree.getRoot()->getJob() != &B)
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

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    return true;
}

bool testDeleteRootWithTwoChildrenOnly()
{
    /*
        ARRANGE
    */

    unsigned int jobId = 1;
    unsigned int expectedSize = 2;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    Job root('r', 100);
    root.setId(jobId++);
    root.updateVRuntime(50);

    Job B('B', 100);
    B.setId(jobId++);
    B.updateVRuntime(40);

    Job C('C', 100);
    C.setId(jobId++);
    C.updateVRuntime(60);

    /*
        ACT
    */

    tree.insert(&root, 1024);
    tree.insert(&B, 1024);
    tree.insert(&C, 1024);
    tree.remove(&root);

    /*
        ASSERT
    */

    if (tree.getRoot()->getJob() != &C)
    {
        return false;
    }

    if (tree.getRoot()->getLeft()->getJob() != &B)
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

    if (!result.hasValidParentPointers)
    {
        return false;
    }

    if (!result.inOrderIsAscending)
    {
        return false;
    }

    return true;
}

/*
    Stress Tests
*/

bool testDeleteLargeNumberOfNodesRandomly()
{
    /*
        ARRANGE
    */

    size_t numberOfJobs = 10000;
    unsigned int expectedSize = 1250;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    auto jobs = generate(numberOfJobs);
    size_t n = numberOfJobs - expectedSize;

    std::vector<Job *> jobPointers;

    /*
        ACT
    */

    for (auto &job : jobs)
    {
        tree.insert(&job, 1024);
        jobPointers.push_back(&job);
    }

    shuffleContainer(jobPointers, 0, jobPointers.size() - 1);

    for (size_t i = 0; i < n; ++i)
    {
        tree.remove(jobPointers[i]);
    }

    /*
        ASSERT
    */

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

bool testDeleteHalfTheNodesInsertedWithIdenticalVruntimes()
{
    /*
        ARRANGE
    */

    size_t numberOfJobs = 5000;
    unsigned int expectedSize = 2500;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    auto jobs = generate(numberOfJobs, false);
    size_t n = jobs.size() / 2;

    /*
        ACT
    */

    for (auto &job : jobs)
    {
        tree.insert(&job, 1024);
    }

    for (size_t i = 0; i < n; ++i)
    {
        tree.remove(&jobs[i]);
    }

    /*
        ASSERT
    */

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

bool testDeleteNodesWithIdenticalVruntimes()
{
    /*
        ARRANGE
    */

    size_t numberOfJobs = 1000;
    unsigned int expectedSize = 0;
    unsigned int expectedWeight = 0;

    BST tree;

    auto jobs = generate(numberOfJobs, false);

    /*
        ACT
    */

    for (auto &job : jobs)
    {
        tree.insert(&job, 1024);
    }

    for (auto &job : jobs)
    {
        tree.remove(&job);
    }

    /*
        ASSERT
    */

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

bool testDeleteHalfTheNodesInserted()
{
    /*
        ARRANGE
    */

    size_t numberOfJobs = 5000;
    unsigned int expectedSize = 2500;
    unsigned int expectedWeight = expectedSize * 1024;

    BST tree;

    auto jobs = generate(numberOfJobs);
    size_t n = jobs.size() / 2;

    /*
        ACT
    */

    for (auto &job : jobs)
    {
        tree.insert(&job, 1024);
    }

    for (size_t i = 0; i < n; ++i)
    {
        tree.remove(&jobs[i]);
    }

    /*
        ASSERT
    */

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

bool testDeleteAllNodesReverseOrderOfInsertion()
{
    /*
        ARRANGE
    */

    size_t numberOfJobs = 1000;
    unsigned int expectedSize = 0;
    unsigned int expectedWeight = 0;

    BST tree;

    auto jobs = generate(numberOfJobs);
    size_t n = jobs.size();

    /*
        ACT
    */

    for (auto &job : jobs)
    {
        tree.insert(&job, 1024);
    }

    for (int i = static_cast<int>(n) - 1; i >= 0; --i)
    {
        tree.remove(&jobs[i]);
    }

    /*
        ASSERT
    */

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

bool testDeleteAllNodesSameOrderOfInsertion()
{
    /*
        ARRANGE
    */

    size_t numberOfJobs = 1000;
    unsigned int expectedSize = 0;
    unsigned int expectedWeight = 0;

    BST tree;

    auto jobs = generate(numberOfJobs);

    /*
        ACT
    */

    for (auto &job : jobs)
    {
        tree.insert(&job, 1024);
    }

    for (auto &job : jobs)
    {
        tree.remove(&job);
    }

    /*
        ASSERT
    */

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