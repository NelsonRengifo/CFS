#include "../include/insertSuite.h"
#include "../include/jobGenerator.h"
#include "../include/validateTree.h"

/*
    Contains Tests
*/

bool testNonExistingNodeIsNotFound()
{
    /*
        ARRANGE
    */

    int PID = 1;

    BST tree{};

    // 50, 40, 60, 70, 30

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(40);

    Process C{PID++, 100};
    C.setvruntime(60);

    Process D{PID++, 100};
    D.setvruntime(70);

    Process E{PID++, 100};
    E.setvruntime(30);

    Process X{PID++, 100};
    X.setvruntime(-1);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);

    /*
        ASSERT
    */

    if (tree.contains(&X))
    {
        return false;
    }

    return true;
}

bool testExistingNodeIsFound()
{
    /*
        ARRANGE
    */

    int PID = 1;

    BST tree{};

    // 50, 40, 60, 70, 30

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(40);

    Process C{PID++, 100};
    C.setvruntime(60);

    Process D{PID++, 100};
    D.setvruntime(70);

    Process E{PID++, 100};
    E.setvruntime(30);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);

    /*
        ASSERT
    */

    if (!tree.contains(&A))
    {
        return false;
    }

    if (!tree.contains(&B))
    {
        return false;
    }

    if (!tree.contains(&C))
    {
        return false;
    }

    if (!tree.contains(&D))
    {
        return false;
    }

    if (!tree.contains(&E))
    {
        return false;
    }

    return true;
}

/*
    Min Tests
*/

bool testMultipleInsertionsWithIdenticalVruntimesMaintainsMin()
{
    /*
        ARRANGE
    */

    int PID = 1;

    BST tree{};

    // 0, 0, 0, 0, 0, 0

    std::vector<Process> processes;
    processes.reserve(6);

    /*
        ACT
    */

    for (size_t i = 0; i < 6; ++i)
    {
        Process p{PID++, 100};
        processes.push_back(p);
    }

    /*
        ASSERT
    */

    for (auto &process : processes)
    {
        Process *before = tree.getMin();
        tree.insert(&process);
        Process *after = tree.getMin();

        if (before == nullptr)
        {
            continue;
        }

        if (before != after)
        {
            return false;
        }
    }

    return true;
}

bool testMultipleInsertionsInAscendingOrderMaintainMin()
{
    /*
        ARRANGE
    */

    int PID = 1;

    BST tree{};

    // 50, 60, 70, 80, 90, 100

    int vruntime = 50;
    std::vector<Process> processes;
    processes.reserve(6);

    /*
        ACT
    */

    for (size_t i = 0; i < 6; ++i)
    {
        Process p{PID++, 100};
        p.setvruntime(vruntime);
        processes.push_back(p);
        vruntime += 10;
    }

    /*
        ASSERT
    */

    for (auto &process : processes)
    {
        Process *before = tree.getMin();
        tree.insert(&process);
        Process *after = tree.getMin();

        if (before == nullptr)
        {
            continue;
        }

        if (before != after)
        {
            return false;
        }
    }

    return true;
}

bool testMultipleInsertionsInDescendingOrderUpdatesMin()
{
    /*
        ARRANGE
    */

    int PID = 1;

    BST tree{};

    // 50, 40, 30, 20, 10, 0

    int vruntime = 50;
    std::vector<Process> processes;
    processes.reserve(6);

    /*
        ACT
    */

    for (size_t i = 0; i < 6; ++i)
    {
        Process p{PID++, 100};
        p.setvruntime(vruntime);
        processes.push_back(p);
        vruntime -= 10;
    }

    /*
        ASSERT
    */

    for (auto &process : processes)
    {
        Process *before = tree.getMin();
        tree.insert(&process);
        Process *after = tree.getMin();

        if (before == after)
        {
            return false;
        }
    }

    return true;
}

/*
    Rotation Tests
*/

bool testRLRotationDeepInTreeWithLeftSubtree()
{
    /*
        ARRANGE
    */

    int PID = 1;
    size_t expectedSize = 8;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 30, 20, 40, 10, 50, 45, 60, 42

    Process A{PID++, 100};
    A.setvruntime(30);

    Process B{PID++, 100};
    B.setvruntime(20);

    Process C{PID++, 100};
    C.setvruntime(40);

    Process D{PID++, 100};
    D.setvruntime(10);

    Process E{PID++, 100};
    E.setvruntime(50);

    Process F{PID++, 100};
    F.setvruntime(45);

    Process G{PID++, 100};
    G.setvruntime(60);

    Process H{PID++, 100};
    H.setvruntime(42);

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

    if (root->getRight()->getLeft()->getProcess() != &C)
    {
        return false;
    }

    if (root->getRight()->getRight()->getProcess() != &E)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getRight()->getProcess() != &H)
    {
        return false;
    }

    if (root->getRight()->getRight()->getRight()->getProcess() != &G)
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

bool testRLRotationDeepInTreeWithRightSubtree()
{
    /*
        ARRANGE
    */

    int PID = 1;
    size_t expectedSize = 8;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 30, 20, 40, 10, 50, 45, 60, 48

    Process A{PID++, 100};
    A.setvruntime(30);

    Process B{PID++, 100};
    B.setvruntime(20);

    Process C{PID++, 100};
    C.setvruntime(40);

    Process D{PID++, 100};
    D.setvruntime(10);

    Process E{PID++, 100};
    E.setvruntime(50);

    Process F{PID++, 100};
    F.setvruntime(45);

    Process G{PID++, 100};
    G.setvruntime(60);

    Process H{PID++, 100};
    H.setvruntime(48);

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

    if (root->getRight()->getLeft()->getProcess() != &C)
    {
        return false;
    }

    if (root->getRight()->getRight()->getProcess() != &E)
    {
        return false;
    }

    if (root->getRight()->getRight()->getLeft()->getProcess() != &H)
    {
        return false;
    }

    if (root->getRight()->getRight()->getRight()->getProcess() != &G)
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

bool testRLRotationAtRootWithLeftSubtree()
{
    /*
        ARRANGE
    */

    int PID = 1;
    size_t expectedSize = 6;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 40, 30, 50, 45, 60, 42

    Process A{PID++, 100};
    A.setvruntime(40);

    Process B{PID++, 100};
    B.setvruntime(30);

    Process C{PID++, 100};
    C.setvruntime(50);

    Process D{PID++, 100};
    D.setvruntime(45);

    Process E{PID++, 100};
    E.setvruntime(60);

    Process F{PID++, 100};
    F.setvruntime(42);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);
    tree.insert(&F);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getProcess() != &D)
    {
        return false;
    }

    if (root->getLeft()->getProcess() != &A)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getProcess() != &B)
    {
        return false;
    }

    if (root->getRight()->getProcess() != &C)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getProcess() != &F)
    {
        return false;
    }

    if (root->getRight()->getRight()->getProcess() != &E)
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

bool testRLRotationAtRootWithRightSubtree()
{
    /*
        ARRANGE
    */

    int PID = 1;
    size_t expectedSize = 6;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 40, 30, 50, 45, 60, 48

    Process A{PID++, 100};
    A.setvruntime(40);

    Process B{PID++, 100};
    B.setvruntime(30);

    Process C{PID++, 100};
    C.setvruntime(50);

    Process D{PID++, 100};
    D.setvruntime(45);

    Process E{PID++, 100};
    E.setvruntime(60);

    Process F{PID++, 100};
    F.setvruntime(48);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);
    tree.insert(&F);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getProcess() != &D)
    {
        return false;
    }

    if (root->getLeft()->getProcess() != &A)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getProcess() != &B)
    {
        return false;
    }

    if (root->getRight()->getProcess() != &C)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getProcess() != &F)
    {
        return false;
    }

    if (root->getRight()->getRight()->getProcess() != &E)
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

bool testRLRotationDeepInTree()
{
    /*
        ARRANGE
    */

    int PID = 1;
    size_t expectedSize = 5;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 40, 30, 50, 60, 55

    Process A{PID++, 100};
    A.setvruntime(40);

    Process B{PID++, 100};
    B.setvruntime(30);

    Process C{PID++, 100};
    C.setvruntime(50);

    Process D{PID++, 100};
    D.setvruntime(60);

    Process E{PID++, 100};
    E.setvruntime(55);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);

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

    if (root->getRight()->getProcess() != &E)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getProcess() != &C)
    {
        return false;
    }

    if (root->getRight()->getRight()->getProcess() != &D)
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

bool testRLRotationAtRoot()
{
    /*
        ARRANGE
    */

    int PID = 1;
    size_t expectedSize = 3;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(60);

    Process C{PID++, 100};
    C.setvruntime(55);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getProcess() != &C)
    {
        return false;
    }

    if (root->getParent() != nullptr)
    {
        return false;
    }

    if (root->getLeft()->getProcess() != &A)
    {
        return false;
    }

    if (root->getRight()->getProcess() != &B)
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

bool testLRRotationDeepInTreeWithRightSubtree()
{
    int PID = 1;
    size_t expectedSize = 11;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 60, 50, 70, 30, 25, 55, 65, 80, 40, 90, 45

    Process A{PID++, 100};
    A.setvruntime(60);

    Process B{PID++, 100};
    B.setvruntime(50);

    Process C{PID++, 100};
    C.setvruntime(70);

    Process D{PID++, 100};
    D.setvruntime(30);

    Process E{PID++, 100};
    E.setvruntime(55);

    Process F{PID++, 100};
    F.setvruntime(65);

    Process G{PID++, 100};
    G.setvruntime(80);

    Process H{PID++, 100};
    H.setvruntime(25);

    Process I{PID++, 100};
    I.setvruntime(40);

    Process J{PID++, 100};
    J.setvruntime(90);

    Process K{PID++, 100};
    K.setvruntime(45);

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

    if (root->getLeft()->getRight()->getLeft()->getProcess() != &K)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getRight()->getProcess() != &E)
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

    if (root->getRight()->getRight()->getRight()->getProcess() != &J)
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

bool testLRRotationDeepInTreeWithLeftSubtree()
{
    /*
        ARRANGE
    */

    int PID = 1;
    size_t expectedSize = 11;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 60, 50, 70, 30, 25, 55, 65, 80, 40, 90, 35

    Process A{PID++, 100};
    A.setvruntime(60);

    Process B{PID++, 100};
    B.setvruntime(50);

    Process C{PID++, 100};
    C.setvruntime(70);

    Process D{PID++, 100};
    D.setvruntime(30);

    Process E{PID++, 100};
    E.setvruntime(55);

    Process F{PID++, 100};
    F.setvruntime(65);

    Process G{PID++, 100};
    G.setvruntime(80);

    Process H{PID++, 100};
    H.setvruntime(25);

    Process I{PID++, 100};
    I.setvruntime(40);

    Process J{PID++, 100};
    J.setvruntime(90);

    Process K{PID++, 100};
    K.setvruntime(35);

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

    if (root->getLeft()->getLeft()->getRight()->getProcess() != &K)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getRight()->getProcess() != &E)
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

    if (root->getRight()->getRight()->getRight()->getProcess() != &J)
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

bool testLRRotationAtRootWithRightSubtree()
{
    /*
        ARRANGE
    */

    int PID = 1;
    size_t expectedSize = 6;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 30, 70, 20, 40, 45

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(30);

    Process C{PID++, 100};
    C.setvruntime(70);

    Process D{PID++, 100};
    D.setvruntime(20);

    Process E{PID++, 100};
    E.setvruntime(40);

    Process F{PID++, 100};
    F.setvruntime(45);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);
    tree.insert(&F);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getProcess() != &E)
    {
        return false;
    }

    if (root->getLeft()->getProcess() != &B)
    {
        return false;
    }

    if (root->getRight()->getProcess() != &A)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getProcess() != &D)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getProcess() != &F)
    {
        return false;
    }

    if (root->getRight()->getRight()->getProcess() != &C)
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

bool testLRRotationAtRootWithLeftSubtree()
{
    /*
        ARRANGE
    */

    int PID = 1;
    size_t expectedSize = 6;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 30, 70, 20, 40, 35

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(30);

    Process C{PID++, 100};
    C.setvruntime(70);

    Process D{PID++, 100};
    D.setvruntime(20);

    Process E{PID++, 100};
    E.setvruntime(40);

    Process F{PID++, 100};
    F.setvruntime(35);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);
    tree.insert(&F);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getProcess() != &E)
    {
        return false;
    }

    if (root->getLeft()->getProcess() != &B)
    {
        return false;
    }

    if (root->getRight()->getProcess() != &A)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getProcess() != &D)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getProcess() != &F)
    {
        return false;
    }

    if (root->getRight()->getRight()->getProcess() != &C)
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

bool testLRRotationDeepInTree()
{
    /*
        ARRANGE
    */

    int PID = 1;
    size_t expectedSize = 5;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 60, 50, 70, 40, 45

    Process A{PID++, 100};
    A.setvruntime(60);

    Process B{PID++, 100};
    B.setvruntime(50);

    Process C{PID++, 100};
    C.setvruntime(70);

    Process D{PID++, 100};
    D.setvruntime(40);

    Process E{PID++, 100};
    E.setvruntime(45);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getProcess() != &A)
    {
        return false;
    }

    if (root->getLeft()->getProcess() != &E)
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

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 3;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(40);

    Process C{PID++, 100};
    C.setvruntime(45);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getProcess() != &C)
    {
        return false;
    }

    if (root->getParent() != nullptr)
    {
        return false;
    }

    if (root->getLeft()->getProcess() != &B)
    {
        return false;
    }

    if (root->getRight()->getProcess() != &A)
    {
        return false;
    }

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 9;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 80, 50, 90, 40, 60, 100, 55, 70, 75

    Process A{PID++, 100};
    A.setvruntime(80);

    Process B{PID++, 100};
    B.setvruntime(50);

    Process C{PID++, 100};
    C.setvruntime(90);

    Process D{PID++, 100};
    D.setvruntime(40);

    Process E{PID++, 100};
    E.setvruntime(60);

    Process F{PID++, 100};
    F.setvruntime(100);

    Process G{PID++, 100};
    G.setvruntime(55);

    Process H{PID++, 100};
    H.setvruntime(70);

    Process I{PID++, 100};
    I.setvruntime(75);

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

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getProcess() != &A)
    {
        return false;
    }

    if (root->getLeft()->getProcess() != &E)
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

    if (root->getLeft()->getLeft()->getProcess() != &B)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getLeft()->getProcess() != &D)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getProcess() != &H)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getRight()->getProcess() != &I)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getRight()->getProcess() != &G)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getRight()->getParent()->getProcess() != &B)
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

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 9;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 40, 60, 30, 55, 70, 65, 80, 90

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

    Process H{PID++, 100};
    H.setvruntime(80);

    Process I{PID++, 100};
    I.setvruntime(90);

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

    const Node *root = tree.getRoot();

    /*
        ARRANGE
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

    if (root->getRight()->getLeft()->getProcess() != &C)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getLeft()->getProcess() != &E)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getRight()->getProcess() != &G)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getRight()->getParent()->getProcess() != &C)
    {
        return false;
    }

    if (root->getRight()->getRight()->getProcess() != &H)
    {
        return false;
    }

    if (root->getRight()->getRight()->getRight()->getProcess() != &I)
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

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 9;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 40, 60, 30, 55, 70, 53, 58, 51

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
    G.setvruntime(53);

    Process H{PID++, 100};
    H.setvruntime(58);

    Process I{PID++, 100};
    I.setvruntime(51);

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

    if (root->getRight()->getProcess() != &E)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getProcess() != &D)
    {
        return false;
    }

    if (root->getRight()->getRight()->getProcess() != &C)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getProcess() != &G)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getLeft()->getProcess() != &I)
    {
        return false;
    }

    if (root->getRight()->getRight()->getLeft()->getProcess() != &H)
    {
        return false;
    }

    if (root->getRight()->getRight()->getLeft()->getParent()->getProcess() != &C)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getLeft()->getProcess() != &I)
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

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 9;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 30, 60, 20, 35, 70, 10, 25, 5

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(30);

    Process C{PID++, 100};
    C.setvruntime(60);

    Process D{PID++, 100};
    D.setvruntime(20);

    Process E{PID++, 100};
    E.setvruntime(35);

    Process F{PID++, 100};
    F.setvruntime(70);

    Process G{PID++, 100};
    G.setvruntime(10);

    Process H{PID++, 100};
    H.setvruntime(25);

    Process I{PID++, 100};
    I.setvruntime(5);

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

    if (root->getLeft()->getLeft()->getProcess() != &G)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getProcess() != &B)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getLeft()->getProcess() != &I)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getLeft()->getProcess() != &H)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getLeft()->getParent()->getProcess() != &B)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getRight()->getProcess() != &E)
    {
        return false;
    }

    if (root->getRight()->getRight()->getProcess() != &F)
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

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 5;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 30, 60, 40, 45

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(30);

    Process C{PID++, 100};
    C.setvruntime(60);

    Process D{PID++, 100};
    D.setvruntime(40);

    Process E{PID++, 100};
    E.setvruntime(45);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getProcess() != &A)
    {
        return false;
    }

    if (root->getRight()->getProcess() != &C)
    {
        return false;
    }

    if (root->getLeft()->getProcess() != &D)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getProcess() != &B)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getProcess() != &E)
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

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 5;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 30, 60, 70, 80

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(30);

    Process C{PID++, 100};
    C.setvruntime(60);

    Process D{PID++, 100};
    D.setvruntime(70);

    Process E{PID++, 100};
    E.setvruntime(80);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);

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

    if (root->getRight()->getLeft()->getProcess() != &C)
    {
        return false;
    }

    if (root->getRight()->getRight()->getProcess() != &E)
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

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 5;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 30, 70, 60, 55

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(30);

    Process C{PID++, 100};
    C.setvruntime(70);

    Process D{PID++, 100};
    D.setvruntime(60);

    Process E{PID++, 100};
    E.setvruntime(55);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);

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

    if (root->getRight()->getLeft()->getProcess() != &E)
    {
        return false;
    }

    if (root->getRight()->getRight()->getProcess() != &C)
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

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 8;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 40, 60, 30, 45, 70, 20, 10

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

    Process H{PID++, 100};
    H.setvruntime(10);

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

    if (root->getRight()->getProcess() != &C)
    {
        return false;
    }

    if (root->getLeft()->getLeft()->getProcess() != &G)
    {
        return false;
    }

    if (root->getRight()->getRight()->getProcess() != &F)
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

    if (root->getLeft()->getLeft()->getRight()->getProcess() != &D)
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

    if (tree.getSize() != expectedSize)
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

    int PID = 1;
    size_t expectedSize = 3;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    Process A{PID++, 100};
    A.setvruntime(30);

    Process B{PID++, 100};
    B.setvruntime(20);

    Process C{PID++, 100};
    C.setvruntime(10);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getProcess() != &B)
    {
        return false;
    }

    if (root->getLeft()->getProcess() != &C)
    {
        return false;
    }

    if (root->getRight()->getProcess() != &A)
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

bool testRRRotationAtRoot()
{
    /*
        ARRANGE
    */

    int PID = 1;
    size_t expectedSize = 3;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    Process A{PID++, 100};
    A.setvruntime(10);

    Process B{PID++, 100};
    B.setvruntime(20);

    Process C{PID++, 100};
    C.setvruntime(30);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getProcess() != &B)
    {
        return false;
    }

    if (root->getLeft()->getProcess() != &A)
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

    int PID = 1;
    size_t expectedSize = 6;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 30, 70, 20, 40, 10

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(30);

    Process C{PID++, 100};
    C.setvruntime(70);

    Process D{PID++, 100};
    D.setvruntime(20);

    Process E{PID++, 100};
    E.setvruntime(40);

    Process F{PID++, 100};
    F.setvruntime(10);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);
    tree.insert(&F);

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

    if (root->getLeft()->getLeft()->getProcess() != &F)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getProcess() != &E)
    {
        return false;
    }

    if (root->getRight()->getRight()->getProcess() != &C)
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

bool testRRRotationAtRootWithSubtree()
{
    /*
        ARRANGE
    */

    int PID = 1;
    size_t expectedSize = 6;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    // 50, 40, 70, 60, 80, 90

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(40);

    Process C{PID++, 100};
    C.setvruntime(70);

    Process D{PID++, 100};
    D.setvruntime(60);

    Process E{PID++, 100};
    E.setvruntime(80);

    Process F{PID++, 100};
    F.setvruntime(90);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);
    tree.insert(&F);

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

    if (root->getLeft()->getLeft()->getProcess() != &B)
    {
        return false;
    }

    if (root->getLeft()->getRight()->getProcess() != &D)
    {
        return false;
    }

    if (root->getRight()->getProcess() != &E)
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
    Insertion Tests
*/

bool testInsertIntoEmptyTree()
{
    /*
        ARRANGE
    */

    int PID = 1;
    size_t expectedSize = 1;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    Process A{PID++, 100};
    A.setvruntime(10);

    /*
        ACT
    */

    tree.insert(&A);

    /*
        ASSERT
    */

    if (tree.getRoot()->getProcess() != &A)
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

    if (tree.getMin() != &A)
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

    int PID = 1;
    size_t expectedSize = 2;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    Process A{PID++, 100};
    A.setvruntime(10);

    Process B{PID++, 100};
    B.setvruntime(5);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);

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

    if (tree.getMin() != &B)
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

    int PID = 1;
    size_t expectedSize = 2;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    Process A{PID++, 100};
    A.setvruntime(10);

    Process B{PID++, 100};
    B.setvruntime(20);

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getProcess() != &A)
    {
        return false;
    }

    if (root->getRight()->getProcess() != &B)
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

    if (tree.getMin() != &A)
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

    int PID = 1;
    size_t expectedSize = 5;
    int expectedWeight = expectedSize * 1024;

    BST tree{};

    Process A{PID++, 100};

    Process B{PID++, 100};

    Process C{PID++, 100};

    Process D{PID++, 100};

    Process E{PID++, 100};

    /*
        ACT
    */

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);
    tree.insert(&D);
    tree.insert(&E);

    const Node *root = tree.getRoot();

    /*
        ASSERT
    */

    if (root->getProcess() != &B)
    {
        return false;
    }

    if (root->getLeft()->getProcess() != &A)
    {
        return false;
    }

    if (root->getRight()->getProcess() != &D)
    {
        return false;
    }

    if (root->getRight()->getLeft()->getProcess() != &C)
    {
        return false;
    }

    if (root->getRight()->getRight()->getProcess() != &E)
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

    if (tree.getMin() != &A)
    {
        return false;
    }

    return true;
}

bool testInsertMaintainsParentPointers()
{
    int PID = 1;

    BST tree{};

    /*
        T1 START
    */

    // 50, 40, 60

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(40);

    Process C{PID++, 100};
    C.setvruntime(60);

    tree.insert(&A);
    tree.insert(&B);
    tree.insert(&C);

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

    Process D{PID++, 100};
    D.setvruntime(30);

    Process E{PID++, 100};
    E.setvruntime(20);

    tree.insert(&D);
    tree.insert(&E);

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

    Process F{PID++, 100};
    F.setvruntime(70);

    Process G{PID++, 100};
    G.setvruntime(80);

    tree.insert(&F);
    tree.insert(&G);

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

    Process H{PID++, 100};
    H.setvruntime(10);

    Process I{PID++, 100};
    I.setvruntime(25);

    Process J{PID++, 100};
    J.setvruntime(5);

    tree.insert(&H);
    tree.insert(&I);
    tree.insert(&J);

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

    Process K{PID++, 100};
    K.setvruntime(75);

    Process L{PID++, 100};
    L.setvruntime(90);

    Process M{PID++, 100};
    M.setvruntime(100);

    tree.insert(&K);
    tree.insert(&L);
    tree.insert(&M);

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

    Process N{PID++, 100};
    N.setvruntime(95);

    tree.insert(&N);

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

    Process O{PID++, 100};
    O.setvruntime(6);

    tree.insert(&O);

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

    int PID = 1;

    BST tree{};

    // 50, 40, 60, 30, 20, 70, 80, 10, 25, 5, 75, 90, 100

    Process A{PID++, 100};
    A.setvruntime(50);

    Process B{PID++, 100};
    B.setvruntime(40);

    Process C{PID++, 100};
    C.setvruntime(60);

    Process D{PID++, 100};
    D.setvruntime(30);

    Process E{PID++, 100};
    E.setvruntime(20);

    Process F{PID++, 100};
    F.setvruntime(70);

    Process G{PID++, 100};
    G.setvruntime(80);

    Process H{PID++, 100};
    H.setvruntime(10);

    Process I{PID++, 100};
    I.setvruntime(25);

    Process J{PID++, 100};
    J.setvruntime(5);

    Process K{PID++, 100};
    K.setvruntime(75);

    Process L{PID++, 100};
    L.setvruntime(90);

    Process M{PID++, 100};
    M.setvruntime(100);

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
    tree.insert(&M);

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

    if (tree.getMin() != &J)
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
    int expectedWeight = numberOfJobs * 1024;

    BST tree{};

    auto jobs = generate(numberOfJobs);

    /*
        ACT
    */

    for (auto &job : jobs)
    {
        tree.insert(&job);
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

    if (tree.getSize() != numberOfJobs)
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
    int expectedWeight = numberOfJobs * 1024;

    BST tree{};

    auto jobs = generate(numberOfJobs, false);

    /*
        ACT
    */

    for (auto &job : jobs)
    {
        tree.insert(&job);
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

    if (tree.getSize() != numberOfJobs)
    {
        return false;
    }

    if (tree.getTotalWeight() != expectedWeight)
    {
        return false;
    }

    return true;
}