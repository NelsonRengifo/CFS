#pragma once

#include "Process.h"

/*
    Contains Tests
*/

bool testNonExistingNodeIsNotFound();
bool testExistingNodeIsFound();

/*
    Min Tests
*/

bool testMultipleInsertionsWithIdenticalVruntimesMaintainsMin();
bool testMultipleInsertionsInAscendingOrderMaintainMin();
bool testMultipleInsertionsInDescendingOrderUpdatesMin();

/*
    Rotation Tests
*/

bool testRLRotationDeepInTreeWithLeftSubtree();
bool testRLRotationDeepInTreeWithRightSubtree();
bool testRLRotationAtRootWithLeftSubtree();
bool testRLRotationAtRootWithRightSubtree();
bool testRLRotationDeepInTree();
bool testRLRotationAtRoot();
bool testLRRotationDeepInTreeWithRightSubtree();
bool testLRRotationDeepInTreeWithLeftSubtree();
bool testLRRotationAtRootWithRightSubtree();
bool testLRRotationAtRootWithLeftSubtree();
bool testLRRotationDeepInTree();
bool testLRRotationAtRoot();
bool testRRRotationDeepInTreeLeftOfParentWithSubtree();
bool testRRRotationDeepInTreeRightOfParentWithSubtree();
bool testLLRotationDeepInTreeRightOfParentWithSubtree();
bool testLLRotationDeepInTreeLeftOfParentWithSubtree();
bool testRRRotationDeepInTreeLeftOfParent();
bool testRRRotationDeepInTreeRightOfParent();
bool testLLRotationDeepInTreeRightOfParent();
bool testLLRotationDeepInTreeLeftOfParent();
bool testLLRotationAtRoot();
bool testRRRotationAtRoot();
bool testLLRotationAtRootWithSubtree();
bool testRRRotationAtRootWithSubtree();

/*
    Insertion Tests
*/

bool testInsertMaintainsAVLBalance();
bool testInsertMaintainsParentPointers();
bool testInsertDuplicateVruntime();
bool testInsertIntoEmptyTree();
bool testInsertLeftChild();
bool testInsertRightChild();

/*
    Stress Tests
*/

bool testInsertLargeNumberOfNodesRandomVruntime();
bool testInsertLargeNumberOfNodesSameVruntime();