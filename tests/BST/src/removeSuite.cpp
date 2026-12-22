#include "../include/removeSuite.h"
#include "../include/jobGenerator.h"
#include "../include/validateTree.h"
#include "../include/shuffle.h"

/*
    Min Tests
*/

bool testDeleteMinDeepInTreeWithChild()
{
    /*
        ARRANGE
    */

    int PID = 1;

    BST tree{};

    // 50, 40, 60, 45

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(40);

    Process C{PID++, 100};
    C.setvruntime(60);

    Process D{PID++, 100};
    D.setvruntime(45);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);

    tree.remove(&B);

    /*
        ASSERT
    */

    return tree.getMin() == &D;
}

bool testDeleteMinDeepInTree()
{
    /*
        ARRANGE
    */

    int PID = 1;

    BST tree{};

    // 50, 40, 60, 30

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(40);

    Process C{PID++, 100};
    C.setvruntime(60);

    Process D{PID++, 100};
    D.setvruntime(30);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);

    tree.remove(&D);

    /*
        ASSERT
    */

    return tree.getMin() == &B;
}

bool testDeleteMinWhenMinIsRoot()
{
    /*
        ARRANGE
    */

    int PID = 1;

    BST tree{};

    /*
        ACT + ASSERT
    */

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(60);

    tree.insert(&A);
    tree.insert(&B);

    tree.remove(&A);

    if (tree.getMin() != &B)
    {
        return false;
    }

    tree.remove(&B);

    if (tree.getMin() != nullptr)
    {
        return false;
    }

    return true;
}

/*
    Subtree Tests
*/

bool testDeleteNodeSuccessorDeepLeftHasChild()
{
    /*
        ARRANGE
    */

    int PID = 1;
    size_t expectedSize = 11;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 40, 60, 30, 45, 35, 55, 70, 35, 52, 65, 80, 68

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(40);

    Process C{PID++, 100};
    C.setvruntime(60);

    Process D{PID++, 100};
    D.setvruntime(30);

    Process E{PID++, 100};
    E.setvruntime(45);

    Process F{PID++, 100};
    F.setvruntime(55);

    Process G{PID++, 100};
    G.setvruntime(70);

    Process H{PID++, 100};
    H.setvruntime(35);

    Process I{PID++, 100};
    I.setvruntime(52);

    Process J{PID++, 100};
    J.setvruntime(65);

    Process K{PID++, 100};
    K.setvruntime(80);

    Process L{PID++, 100};
    L.setvruntime(68);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);
    tree.insert(&F);
    tree.insert(&G);
    tree.insert(&H);
    tree.insert(&I);
    tree.insert(&J);
    tree.insert(&K);
    tree.insert(&L);

    tree.remove(&C);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getProcess() != &A)
    {
        return false;
    }

    if (root->getLeft()->getProcess() != &B)
    {
        return false;
    }

    if (root->getRight()->getProcess() != &J)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getProcess() != &D)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getProcess() != &E)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getProcess() != &F)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getLeft()->getProcess() != &I)
    {
        return false;
    }

    if (root->getRight()->getRight()->getProcess() != &G)
    {
        return false;
    }

    if (root->getRight()->getRight()->getLeft()->getProcess() != &L)
    {
        return false;
    }

    if (root->getRight()->getRight()->getRight()->getProcess() != &K)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 11;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 40, 70, 30, 45, 60, 80, 20, 43, 46, 90, 47

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(40);

    Process C{PID++, 100};
    C.setvruntime(70);

    Process D{PID++, 100};
    D.setvruntime(30);

    Process E{PID++, 100};
    E.setvruntime(45);

    Process F{PID++, 100};
    F.setvruntime(60);

    Process G{PID++, 100};
    G.setvruntime(80);

    Process H{PID++, 100};
    H.setvruntime(20);

    Process I{PID++, 100};
    I.setvruntime(43);

    Process J{PID++, 100};
    J.setvruntime(46);

    Process K{PID++, 100};
    K.setvruntime(90);

    Process L{PID++, 100};
    L.setvruntime(47);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);
    tree.insert(&F);
    tree.insert(&G);
    tree.insert(&H);
    tree.insert(&I);
    tree.insert(&J);
    tree.insert(&K);
    tree.insert(&L);

    tree.remove(&B);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getProcess() != &A)
    {
        return false;
    }

    if (root->getLeft()->getProcess() != &I)
    {
        return false;
    }

    if (root->getRight()->getProcess() != &C)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getProcess() != &D)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getProcess() != &J)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getLeft()->getProcess() != &H)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getLeft()->getProcess() != &E)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getRight()->getProcess() != &L)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getProcess() != &F)
    {
        return false;
    }

    if (root->getRight()->getRight()->getProcess() != &G)
    {
        return false;
    }

    if (root->getRight()->getRight()->getRight()->getProcess() != &K)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 10;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 30, 60, 20, 40, 55, 52, 70, 65, 80, 90

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(30);

    Process C{PID++, 100};
    C.setvruntime(60);

    Process D{PID++, 100};
    D.setvruntime(20);

    Process E{PID++, 100};
    E.setvruntime(40);

    Process F{PID++, 100};
    F.setvruntime(55);

    Process G{PID++, 100};
    G.setvruntime(70);

    Process H{PID++, 100};
    H.setvruntime(52);

    Process I{PID++, 100};
    I.setvruntime(65);

    Process J{PID++, 100};
    J.setvruntime(80);

    Process K{PID++, 100};
    K.setvruntime(90);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);
    tree.insert(&F);
    tree.insert(&G);
    tree.insert(&H);
    tree.insert(&I);
    tree.insert(&J);
    tree.insert(&K);

    tree.remove(&B);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getProcess() != &C)
    {
        return false;
    }

    if (root->getLeft()->getProcess() != &A)
    {
        return false;
    }

    if (root->getRight()->getProcess() != &G)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getProcess() != &E)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getLeft()->getProcess() != &H)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getProcess() != &I)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getProcess() != &F)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getLeft()->getProcess() != &D)
    {
        return false;
    }

    if (root->getRight()->getRight()->getRight()->getProcess() != &K)
    {
        return false;
    }

    if (root->getRight()->getRight()->getProcess() != &J)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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
    /*}
        ARRANGE
    */

    int PID = 1;
    size_t expectedSize = 11;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 40, 60, 30, 45, 55, 70, 20, 35, 48, 80, 10

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(40);

    Process C{PID++, 100};
    C.setvruntime(60);

    Process D{PID++, 100};
    D.setvruntime(30);

    Process E{PID++, 100};
    E.setvruntime(45);

    Process F{PID++, 100};
    F.setvruntime(55);

    Process G{PID++, 100};
    G.setvruntime(70);

    Process H{PID++, 100};
    H.setvruntime(20);

    Process I{PID++, 100};
    I.setvruntime(35);

    Process J{PID++, 100};
    J.setvruntime(48);

    Process K{PID++, 100};
    K.setvruntime(80);

    Process L{PID++, 100};
    L.setvruntime(10);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);
    tree.insert(&F);
    tree.insert(&G);
    tree.insert(&H);
    tree.insert(&I);
    tree.insert(&J);
    tree.insert(&K);
    tree.insert(&L);

    tree.remove(&C);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getProcess() != &B)
    {
        return false;
    }

    if (root->getLeft()->getProcess() != &D)
    {
        return false;
    }

    if (root->getRight()->getProcess() != &A)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getProcess() != &H)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getProcess() != &E)
    {
        return false;
    }

    if (root->getRight()->getRight()->getProcess() != &G)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getProcess() != &I)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getLeft()->getProcess() != &L)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getRight()->getProcess() != &J)
    {
        return false;
    }

    if (root->getRight()->getRight()->getLeft()->getProcess() != &F)
    {
        return false;
    }

    if (root->getRight()->getRight()->getRight()->getProcess() != &K)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 6;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 40, 60, 30, 55, 70, 80

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(40);

    Process C{PID++, 100};
    C.setvruntime(60);

    Process D{PID++, 100};
    D.setvruntime(30);

    Process E{PID++, 100};
    E.setvruntime(55);

    Process F{PID++, 100};
    F.setvruntime(70);

    Process G{PID++, 100};
    G.setvruntime(80);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);
    tree.insert(&F);
    tree.insert(&G);

    tree.remove(&C);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getProcess() != &A)
    {
        return false;
    }

    if (root->getLeft()->getProcess() != &B)
    {
        return false;
    }

    if (root->getRight()->getProcess() != &F)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getProcess() != &D)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getProcess() != &E)
    {
        return false;
    }

    if (root->getRight()->getRight()->getProcess() != &G)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 11;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 40, 60, 30, 45, 55, 70, 20, 52, 65, 80, 63

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(40);

    Process C{PID++, 100};
    C.setvruntime(60);

    Process D{PID++, 100};
    D.setvruntime(30);

    Process E{PID++, 100};
    E.setvruntime(45);

    Process F{PID++, 100};
    F.setvruntime(55);

    Process G{PID++, 100};
    G.setvruntime(70);

    Process H{PID++, 100};
    H.setvruntime(20);

    Process I{PID++, 100};
    I.setvruntime(52);

    Process J{PID++, 100};
    J.setvruntime(65);

    Process K{PID++, 100};
    K.setvruntime(80);

    Process L{PID++, 100};
    L.setvruntime(63);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);
    tree.insert(&F);
    tree.insert(&G);
    tree.insert(&H);
    tree.insert(&I);
    tree.insert(&J);
    tree.insert(&K);
    tree.insert(&L);

    tree.remove(&F);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getProcess() != &A)
    {
        return false;
    }

    if (root->getLeft()->getProcess() != &B)
    {
        return false;
    }

    if (root->getRight()->getProcess() != &J)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getProcess() != &D)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getProcess() != &E)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getLeft()->getProcess() != &H)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getProcess() != &C)
    {
        return false;
    }

    if (root->getRight()->getRight()->getProcess() != &G)
    {
        return false;
    }

    if (root->getRight()->getRight()->getRight()->getProcess() != &K)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getLeft()->getProcess() != &I)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getRight()->getProcess() != &L)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 11;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 40, 60, 35, 45, 55, 70, 20, 38, 49, 80, 39

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(40);

    Process C{PID++, 100};
    C.setvruntime(60);

    Process D{PID++, 100};
    D.setvruntime(35);

    Process E{PID++, 100};
    E.setvruntime(45);

    Process F{PID++, 100};
    F.setvruntime(55);

    Process G{PID++, 100};
    G.setvruntime(70);

    Process H{PID++, 100};
    H.setvruntime(20);

    Process I{PID++, 100};
    I.setvruntime(38);

    Process J{PID++, 100};
    J.setvruntime(49);

    Process K{PID++, 100};
    K.setvruntime(80);

    Process L{PID++, 100};
    L.setvruntime(39);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);
    tree.insert(&F);
    tree.insert(&G);
    tree.insert(&H);
    tree.insert(&I);
    tree.insert(&J);
    tree.insert(&K);
    tree.insert(&L);

    tree.remove(&E);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getProcess() != &A)
    {
        return false;
    }

    if (root->getLeft()->getProcess() != &I)
    {
        return false;
    }

    if (root->getRight()->getProcess() != &C)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getProcess() != &D)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getProcess() != &B)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getLeft()->getProcess() != &H)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getLeft()->getProcess() != &L)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getRight()->getProcess() != &J)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getProcess() != &F)
    {
        return false;
    }

    if (root->getRight()->getRight()->getProcess() != &G)
    {
        return false;
    }

    if (root->getRight()->getRight()->getRight()->getProcess() != &K)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 11;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 40, 60, 30, 45, 55, 70, 20, 53, 65, 80, 90

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(40);

    Process C{PID++, 100};
    C.setvruntime(60);

    Process D{PID++, 100};
    D.setvruntime(30);

    Process E{PID++, 100};
    E.setvruntime(45);

    Process F{PID++, 100};
    F.setvruntime(55);

    Process G{PID++, 100};
    G.setvruntime(70);

    Process H{PID++, 100};
    H.setvruntime(20);

    Process I{PID++, 100};
    I.setvruntime(53);

    Process J{PID++, 100};
    J.setvruntime(65);

    Process K{PID++, 100};
    K.setvruntime(80);

    Process L{PID++, 100};
    L.setvruntime(90);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);
    tree.insert(&F);
    tree.insert(&G);
    tree.insert(&H);
    tree.insert(&I);
    tree.insert(&J);
    tree.insert(&K);
    tree.insert(&L);

    tree.remove(&F);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getProcess() != &A)
    {
        return false;
    }

    if (root->getLeft()->getProcess() != &B)
    {
        return false;
    }

    if (root->getRight()->getProcess() != &G)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getProcess() != &D)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getProcess() != &E)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getLeft()->getProcess() != &H)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getProcess() != &C)
    {
        return false;
    }

    if (root->getRight()->getRight()->getProcess() != &K)
    {
        return false;
    }

    if (root->getRight()->getRight()->getRight()->getProcess() != &L)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getLeft()->getProcess() != &I)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getRight()->getProcess() != &J)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 11;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 40, 60, 30, 45, 55, 70, 20, 35, 46, 80, 10

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(40);

    Process C{PID++, 100};
    C.setvruntime(60);

    Process D{PID++, 100};
    D.setvruntime(30);

    Process E{PID++, 100};
    E.setvruntime(45);

    Process F{PID++, 100};
    F.setvruntime(55);

    Process G{PID++, 100};
    G.setvruntime(70);

    Process H{PID++, 100};
    H.setvruntime(20);

    Process I{PID++, 100};
    I.setvruntime(35);

    Process J{PID++, 100};
    J.setvruntime(46);

    Process K{PID++, 100};
    K.setvruntime(80);

    Process L{PID++, 100};
    L.setvruntime(10);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);
    tree.insert(&F);
    tree.insert(&G);
    tree.insert(&H);
    tree.insert(&I);
    tree.insert(&J);
    tree.insert(&K);
    tree.insert(&L);

    tree.remove(&E);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getProcess() != &A)
    {
        return false;
    }

    if (root->getLeft()->getProcess() != &D)
    {
        return false;
    }

    if (root->getRight()->getProcess() != &C)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getProcess() != &H)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getLeft()->getProcess() != &L)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getProcess() != &B)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getLeft()->getProcess() != &I)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getRight()->getProcess() != &J)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getProcess() != &F)
    {
        return false;
    }

    if (root->getRight()->getRight()->getProcess() != &G)
    {
        return false;
    }

    if (root->getRight()->getRight()->getRight()->getProcess() != &K)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 6;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 40, 60, 30, 55, 70, 58

    Process root{PID++, 100};
    root.setvruntime(50);

    Process A{PID++, 100};
    A.setvruntime(40);

    Process B{PID++, 100};
    B.setvruntime(60);

    Process C{PID++, 100};
    C.setvruntime(30);

    Process D{PID++, 100};
    D.setvruntime(55);

    Process E{PID++, 100};
    E.setvruntime(70);

    Process F{PID++, 100};
    F.setvruntime(58);

    /*
        ACT
    */

    tree.insert(&root);
    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);
    tree.insert(&F);

    tree.remove(&A);

    const Node *newRoot = tree.getRoot();

    /*
        ASSERT
    */

    if (newRoot->getProcess() != &D)
    {
        return false;
    }

    if (newRoot->getLeft()->getProcess() != &root)
    {
        return false;
    }

    if (newRoot->getRight()->getProcess() != &B)
    {
        return false;
    }

    if (newRoot->getLeft()->getLeft()->getProcess() != &C)
    {
        return false;
    }

    if (newRoot->getRight()->getRight()->getProcess() != &E)
    {
        return false;
    }

    if (newRoot->getRight()->getLeft()->getProcess() != &F)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 6;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 40, 60, 30, 48, 70, 45

    Process root{PID++, 100};
    root.setvruntime(50);

    Process A{PID++, 100};
    A.setvruntime(40);

    Process B{PID++, 100};
    B.setvruntime(60);

    Process C{PID++, 100};
    C.setvruntime(30);

    Process D{PID++, 100};
    D.setvruntime(48);

    Process E{PID++, 100};
    E.setvruntime(70);

    Process F{PID++, 100};
    F.setvruntime(45);

    /*
        ACT
    */

    tree.insert(&root);
    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);
    tree.insert(&F);

    tree.remove(&B);

    const Node *newRoot = tree.getRoot();

    /*
        ASSERT
    */

    if (newRoot->getProcess() != &D)
    {
        return false;
    }

    if (newRoot->getLeft()->getProcess() != &A)
    {
        return false;
    }

    if (newRoot->getRight()->getProcess() != &root)
    {
        return false;
    }

    if (newRoot->getLeft()->getLeft()->getProcess() != &C)
    {
        return false;
    }

    if (newRoot->getRight()->getRight()->getProcess() != &E)
    {
        return false;
    }

    if (newRoot->getLeft()->getRight()->getProcess() != &F)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 7;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 40, 60, 30, 55, 70, 52, 80

    Process root{PID++, 100};
    root.setvruntime(50);

    Process A{PID++, 100};
    A.setvruntime(40);

    Process B{PID++, 100};
    B.setvruntime(60);

    Process C{PID++, 100};
    C.setvruntime(30);

    Process D{PID++, 100};
    D.setvruntime(55);

    Process E{PID++, 100};
    E.setvruntime(70);

    Process F{PID++, 100};
    F.setvruntime(52);

    Process G{PID++, 100};
    G.setvruntime(80);

    /*
        ACT
    */

    tree.insert(&root);
    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);
    tree.insert(&F);
    tree.insert(&G);

    tree.remove(&A);

    const Node *newRoot = tree.getRoot();

    /*
        ASSERT
    */

    if (newRoot->getProcess() != &B)
    {
        return false;
    }

    if (newRoot->getLeft()->getProcess() != &root)
    {
        return false;
    }

    if (newRoot->getRight()->getProcess() != &E)
    {
        return false;
    }

    if (newRoot->getLeft()->getLeft()->getProcess() != &C)
    {
        return false;
    }

    if (newRoot->getRight()->getRight()->getProcess() != &G)
    {
        return false;
    }

    if (newRoot->getLeft()->getRight()->getProcess() != &D)
    {
        return false;
    }

    if (newRoot->getLeft()->getRight()->getLeft()->getProcess() != &F)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 7;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 40, 60, 30, 45, 70, 20, 48

    Process root{PID++, 100};
    root.setvruntime(50);

    Process A{PID++, 100};
    A.setvruntime(40);

    Process B{PID++, 100};
    B.setvruntime(60);

    Process C{PID++, 100};
    C.setvruntime(30);

    Process D{PID++, 100};
    D.setvruntime(45);

    Process E{PID++, 100};
    E.setvruntime(70);

    Process F{PID++, 100};
    F.setvruntime(20);

    Process G{PID++, 100};
    G.setvruntime(48);

    /*
        ACT
    */

    tree.insert(&root);
    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);
    tree.insert(&F);
    tree.insert(&G);

    tree.remove(&B);

    const Node *newRoot = tree.getRoot();

    /*
        ASSERT
    */

    if (newRoot->getProcess() != &A)
    {
        return false;
    }

    if (newRoot->getLeft()->getProcess() != &C)
    {
        return false;
    }

    if (newRoot->getRight()->getProcess() != &root)
    {
        return false;
    }

    if (newRoot->getLeft()->getLeft()->getProcess() != &F)
    {
        return false;
    }

    if (newRoot->getRight()->getLeft()->getProcess() != &D)
    {
        return false;
    }

    if (newRoot->getRight()->getRight()->getProcess() != &E)
    {
        return false;
    }

    if (newRoot->getRight()->getLeft()->getRight()->getProcess() != &G)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 3;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 40, 60, 55

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(40);

    Process C{PID++, 100};
    C.setvruntime(60);

    Process D{PID++, 100};
    D.setvruntime(55);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);

    tree.remove(&C);

    const Node *root = tree.getRoot();
    /*
        ASSERT
    */

    if (root->getProcess() != &A)
    {
        return false;
    }

    if (root->getLeft()->getProcess() != &B)
    {
        return false;
    }

    if (root->getRight()->getProcess() != &D)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 3;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 40, 60, 30

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(40);

    Process C{PID++, 100};
    C.setvruntime(60);

    Process D{PID++, 100};
    D.setvruntime(30);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);

    tree.remove(&B);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getProcess() != &A)
    {
        return false;
    }

    if (root->getLeft()->getProcess() != &D)
    {
        return false;
    }

    if (root->getRight()->getProcess() != &C)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 2;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(40);

    Process C{PID++, 100};
    C.setvruntime(60);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);

    tree.remove(&C);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getProcess() != &A)
    {
        return false;
    }

    if (root->getLeft()->getProcess() != &B)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 3;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 40, 60, 70

    Process root{PID++, 100};
    root.setvruntime(50);

    Process A{PID++, 100};
    A.setvruntime(40);

    Process B{PID++, 100};
    B.setvruntime(60);

    Process C{PID++, 100};
    C.setvruntime(70);

    /*
        ACT
    */

    tree.insert(&root);
    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);

    tree.remove(&A);

    const Node *newRoot = tree.getRoot();

    /*
        ASSERT
    */

    if (newRoot->getProcess() != &B)
    {
        return false;
    }

    if (newRoot->getLeft()->getProcess() != &root)
    {
        return false;
    }

    if (newRoot->getRight()->getProcess() != &C)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 3;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 40, 60, 30

    Process root{PID++, 100};
    root.setvruntime(50);

    Process A{PID++, 100};
    A.setvruntime(40);

    Process B{PID++, 100};
    B.setvruntime(60);

    Process C{PID++, 100};
    C.setvruntime(30);

    /*
        ACT
    */

    tree.insert(&root);
    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);

    tree.remove(&B);

    const Node *newRoot = tree.getRoot();

    /*
        ASSERT
    */

    if (newRoot->getProcess() != &A)
    {
        return false;
    }

    if (newRoot->getLeft()->getProcess() != &C)
    {
        return false;
    }

    if (newRoot->getRight()->getProcess() != &root)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 6;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 40, 60, 30, 55, 70, 80

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(40);

    Process C{PID++, 100};
    C.setvruntime(60);

    Process D{PID++, 100};
    D.setvruntime(30);

    Process E{PID++, 100};
    E.setvruntime(55);

    Process F{PID++, 100};
    F.setvruntime(70);

    Process G{PID++, 100};
    G.setvruntime(80);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);
    tree.insert(&F);
    tree.insert(&G);

    tree.remove(&E);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getProcess() != &A)
    {
        return false;
    }

    if (root->getLeft()->getProcess() != &B)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getProcess() != &D)
    {
        return false;
    }

    if (root->getRight()->getProcess() != &F)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getProcess() != &C)
    {
        return false;
    }

    if (root->getRight()->getRight()->getProcess() != &G)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 6;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 40, 60, 30, 45, 70, 35

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(40);

    Process C{PID++, 100};
    C.setvruntime(60);

    Process D{PID++, 100};
    D.setvruntime(30);

    Process E{PID++, 100};
    E.setvruntime(45);

    Process F{PID++, 100};
    F.setvruntime(70);

    Process G{PID++, 100};
    G.setvruntime(35);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);
    tree.insert(&F);
    tree.insert(&G);

    tree.remove(&E);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getProcess() != &A)
    {
        return false;
    }

    if (root->getLeft()->getProcess() != &G)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getProcess() != &D)
    {
        return false;
    }

    if (root->getRight()->getProcess() != &C)
    {
        return false;
    }

    if (root->getRight()->getRight()->getProcess() != &F)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getProcess() != &B)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 6;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 40, 60, 30, 45, 70, 20

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(40);

    Process C{PID++, 100};
    C.setvruntime(60);

    Process D{PID++, 100};
    D.setvruntime(30);

    Process E{PID++, 100};
    E.setvruntime(45);

    Process F{PID++, 100};
    F.setvruntime(70);

    Process G{PID++, 100};
    G.setvruntime(20);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);
    tree.insert(&F);
    tree.insert(&G);

    tree.remove(&E);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getProcess() != &A)
    {
        return false;
    }

    if (root->getLeft()->getProcess() != &D)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getProcess() != &G)
    {
        return false;
    }

    if (root->getRight()->getProcess() != &C)
    {
        return false;
    }

    if (root->getRight()->getRight()->getProcess() != &F)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getProcess() != &B)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 6;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 40, 60, 30, 55, 70, 65

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(40);

    Process C{PID++, 100};
    C.setvruntime(60);

    Process D{PID++, 100};
    D.setvruntime(30);

    Process E{PID++, 100};
    E.setvruntime(55);

    Process F{PID++, 100};
    F.setvruntime(70);

    Process G{PID++, 100};
    G.setvruntime(65);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);
    tree.insert(&F);
    tree.insert(&G);

    tree.remove(&E);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getProcess() != &A)
    {
        return false;
    }

    if (root->getLeft()->getProcess() != &B)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getProcess() != &D)
    {
        return false;
    }

    if (root->getRight()->getProcess() != &G)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getProcess() != &C)
    {
        return false;
    }

    if (root->getRight()->getRight()->getProcess() != &F)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 6;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 40, 60, 30, 55, 70, 80

    Process root{PID++, 100};
    root.setvruntime(50);

    Process A{PID++, 100};
    A.setvruntime(40);

    Process B{PID++, 100};
    B.setvruntime(60);

    Process C{PID++, 100};
    C.setvruntime(30);

    Process D{PID++, 100};
    D.setvruntime(55);

    Process E{PID++, 100};
    E.setvruntime(70);

    Process F{PID++, 100};
    F.setvruntime(80);

    /*
        ACT
    */

    tree.insert(&root);
    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);
    tree.insert(&F);

    tree.remove(&root);

    /*
        ASSERT
    */

    const Node *newRoot = tree.getRoot();

    if (newRoot->getProcess() != &D)
    {
        return false;
    }

    if (newRoot->getLeft()->getProcess() != &A)
    {
        return false;
    }

    if (newRoot->getRight()->getProcess() != &E)
    {
        return false;
    }

    if (newRoot->getLeft()->getLeft()->getProcess() != &C)
    {
        return false;
    }

    if (newRoot->getRight()->getLeft()->getProcess() != &B)
    {
        return false;
    }

    if (newRoot->getRight()->getRight()->getProcess() != &F)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 3;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 40, 60, 30

    Process root{PID++, 100};
    root.setvruntime(50);

    Process A{PID++, 100};
    A.setvruntime(40);

    Process B{PID++, 100};
    B.setvruntime(60);

    Process C{PID++, 100};
    C.setvruntime(30);

    /*
        ACT
    */

    tree.insert(&root);
    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);

    tree.remove(&root);

    /*
        ASSERT
    */

    const Node *newRoot = tree.getRoot();

    if (newRoot->getProcess() != &A)
    {
        return false;
    }

    if (newRoot->getLeft()->getProcess() != &C)
    {
        return false;
    }

    if (newRoot->getRight()->getProcess() != &B)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 11;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 40, 60, 30, 45, 58, 70, 25, 56, 59, 80, 57

    Process root{PID++, 100};
    root.setvruntime(50);

    Process A{PID++, 100};
    A.setvruntime(40);

    Process B{PID++, 100};
    B.setvruntime(60);

    Process C{PID++, 100};
    C.setvruntime(30);

    Process D{PID++, 100};
    D.setvruntime(45);

    Process E{PID++, 100};
    E.setvruntime(58);

    Process F{PID++, 100};
    F.setvruntime(70);

    Process G{PID++, 100};
    G.setvruntime(25);

    Process H{PID++, 100};
    H.setvruntime(56);

    Process I{PID++, 100};
    I.setvruntime(59);

    Process J{PID++, 100};
    J.setvruntime(80);

    Process K{PID++, 100};
    K.setvruntime(57);

    /*
        ACT
    */

    tree.insert(&root);
    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);
    tree.insert(&F);
    tree.insert(&G);
    tree.insert(&H);
    tree.insert(&I);
    tree.insert(&J);
    tree.insert(&K);

    tree.remove(&root);

    /*
        ASSERT
    */

    const Node *newRoot = tree.getRoot();

    if (newRoot->getProcess() != &H)
    {
        return false;
    }

    if (newRoot->getLeft()->getProcess() != &A)
    {
        return false;
    }

    if (newRoot->getLeft()->getLeft()->getProcess() != &C)
    {
        return false;
    }

    if (newRoot->getLeft()->getRight()->getProcess() != &D)
    {
        return false;
    }

    if (newRoot->getLeft()->getLeft()->getLeft()->getProcess() != &G)
    {
        return false;
    }

    if (newRoot->getRight()->getProcess() != &B)
    {
        return false;
    }

    if (newRoot->getRight()->getLeft()->getProcess() != &E)
    {
        return false;
    }

    if (newRoot->getRight()->getRight()->getProcess() != &F)
    {
        return false;
    }

    if (newRoot->getRight()->getLeft()->getRight()->getProcess() != &I)
    {
        return false;
    }

    if (newRoot->getRight()->getLeft()->getLeft()->getProcess() != &K)
    {
        return false;
    }

    if (newRoot->getRight()->getRight()->getRight()->getProcess() != &J)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 7;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 40, 60, 30, 58, 70, 57, 59

    Process root{PID++, 100};
    root.setvruntime(50);

    Process A{PID++, 100};
    A.setvruntime(40);

    Process B{PID++, 100};
    B.setvruntime(60);

    Process C{PID++, 100};
    C.setvruntime(30);

    Process D{PID++, 100};
    D.setvruntime(58);

    Process E{PID++, 100};
    E.setvruntime(70);

    Process F{PID++, 100};
    F.setvruntime(57);

    Process G{PID++, 100};
    G.setvruntime(59);

    /*
        ACT
    */

    tree.insert(&root);
    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);
    tree.insert(&F);
    tree.insert(&G);

    tree.remove(&root);

    /*
        ASSERT
    */

    const Node *newRoot = tree.getRoot();

    if (newRoot->getProcess() != &F)
    {
        return false;
    }

    if (newRoot->getLeft()->getProcess() != &A)
    {
        return false;
    }

    if (newRoot->getLeft()->getLeft()->getProcess() != &C)
    {
        return false;
    }

    if (newRoot->getRight()->getProcess() != &B)
    {
        return false;
    }

    if (newRoot->getRight()->getLeft()->getProcess() != &D)
    {
        return false;
    }

    if (newRoot->getRight()->getRight()->getProcess() != &E)
    {
        return false;
    }

    if (newRoot->getRight()->getLeft()->getRight()->getProcess() != &G)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 6;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 40, 60, 45, 70, 65, 80

    Process root{PID++, 100};
    root.setvruntime(50);

    Process A{PID++, 100};
    A.setvruntime(40);

    Process B{PID++, 100};
    B.setvruntime(60);

    Process C{PID++, 100};
    C.setvruntime(45);

    Process D{PID++, 100};
    D.setvruntime(70);

    Process E{PID++, 100};
    E.setvruntime(65);

    Process F{PID++, 100};
    F.setvruntime(80);

    /*
        ACT
    */

    tree.insert(&root);
    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);
    tree.insert(&F);

    tree.remove(&root);

    /*
        ASSERT
    */

    const Node *newRoot = tree.getRoot();

    if (newRoot->getProcess() != &B)
    {
        return false;
    }

    if (newRoot->getLeft()->getProcess() != &A)
    {
        return false;
    }

    if (newRoot->getLeft()->getRight()->getProcess() != &C)
    {
        return false;
    }

    if (newRoot->getRight()->getProcess() != &D)
    {
        return false;
    }

    if (newRoot->getRight()->getLeft()->getProcess() != &E)
    {
        return false;
    }

    if (newRoot->getRight()->getRight()->getProcess() != &F)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 0;
    int expectedWeight = 0;

    BST tree{};

    Process root{PID++, 100};
    root.setvruntime(50);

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

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 0;
    int expectedWeight = 0;

    BST tree{};

    Process root{PID++, 100};
    root.setvruntime(50);

    /*
        ACT
    */

    tree.insert(&root);
    tree.remove(&root);

    /*
        ASSERT
    */

    if (tree.getRoot() != nullptr)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 1;
    int expectedWeight = 1024;

    BST tree{};

    Process root{PID++, 100};
    root.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(60);

    /*
        ACT
    */

    tree.insert(&root);
    tree.insert(&B);
    tree.remove(&root);

    /*
        ASSERT
    */

    if (tree.getRoot()->getProcess() != &B)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 1;
    int expectedWeight = 1024;

    BST tree{};

    Process root{PID++, 100};
    root.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(40);

    /*
        ACT
    */

    tree.insert(&root);
    tree.insert(&B);
    tree.remove(&root);

    /*
        ASSERT
    */

    if (tree.getRoot()->getProcess() != &B)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 2;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    Process root{PID++, 100};
    root.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(40);

    Process C{PID++, 100};
    C.setvruntime(60);

    /*
        ACT
    */

    tree.insert(&root);
    tree.insert(&B);
    tree.insert(&C);
    tree.remove(&root);

    /*
        ASSERT
    */

    if (tree.getRoot()->getProcess() != &C)
    {
        return false;
    }

    if (tree.getRoot()->getLeft()->getProcess() != &B)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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
    size_t expectedSize = 1250;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    auto jobs = generate(numberOfJobs);
    size_t n = numberOfJobs - expectedSize;

    std::vector<Process *> pptrs;

    /*
        ACT
    */

    for (auto &job : jobs)
    {
        tree.insert(&job);
        pptrs.push_back(&job);
    }

    shuffleContainer(pptrs, 0, pptrs.size() - 1);

    for (size_t i = 0; i < n; ++i)
    {
        tree.remove(pptrs[i]);
    }

    /*
        ASSERT
    */

    if (tree.getSize() != expectedSize)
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
    size_t expectedSize = 2500;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    auto jobs = generate(numberOfJobs, false);
    size_t n = jobs.size() / 2;

    /*
        ACT
    */

    for (auto &job : jobs)
    {
        tree.insert(&job);
    }

    for (size_t i = 0; i < n; ++i)
    {
        tree.remove(&jobs[i]);
    }

    /*
        ASSERT
    */

    if (tree.getSize() != expectedSize)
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
    size_t expectedSize = 0;
    int expectedWeight = 0;

    BST tree{};

    auto jobs = generate(numberOfJobs, false);

    /*
        ACT
    */

    for (auto &job : jobs)
    {
        tree.insert(&job);
    }

    for (auto &job : jobs)
    {
        tree.remove(&job);
    }

    /*
        ASSERT
    */

    if (tree.getSize() != expectedSize)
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
    size_t expectedSize = 2500;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    auto jobs = generate(numberOfJobs);
    size_t n = jobs.size() / 2;

    /*
        ACT
    */

    for (auto &job : jobs)
    {
        tree.insert(&job);
    }

    for (size_t i = 0; i < n; ++i)
    {
        tree.remove(&jobs[i]);
    }

    /*
        ASSERT
    */

    if (tree.getSize() != expectedSize)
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
    size_t expectedSize = 0;
    int expectedWeight = 0;

    BST tree{};

    auto jobs = generate(numberOfJobs);
    size_t n = jobs.size();

    /*
        ACT
    */

    for (auto &job : jobs)
    {
        tree.insert(&job);
    }

    for (int i = static_cast<int>(n) - 1; i >= 0; --i)
    {
        tree.remove(&jobs[i]);
    }

    /*
        ASSERT
    */

    if (tree.getSize() != expectedSize) // FAILED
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

    if (tree.getMin() != nullptr)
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
    size_t expectedSize = 0;
    int expectedWeight = 0;

    BST tree{};

    auto jobs = generate(numberOfJobs);

    /*
        ACT
    */

    for (auto &job : jobs)
    {
        tree.insert(&job);
    }

    for (auto &job : jobs)
    {
        tree.remove(&job);
    }

    /*
        ASSERT
    */

    if (tree.getSize() != expectedSize)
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