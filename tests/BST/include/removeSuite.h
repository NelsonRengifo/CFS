#pragma once

#include "Process.h"

/*
    Min Tests
*/

bool testDeleteMinDeepInTreeWithChild();
bool testDeleteMinDeepInTree();
bool testDeleteMinWhenMinIsRoot();

/*
    Subtree Tests
*/

bool testDeleteNodeSuccessorDeepLeftHasChild();
bool testDeleteNodeSuccessorDeepLeftNoChild();
bool testDeleteNodeSuccessorImmediateRightTriggersRRAtRoot();
bool testDeleteNodeSuccessorImmediateRightTriggersLLAtRoot();
bool testDeleteNodeSuccessorImmediateRight();
bool testDeleteNodeWithOneChildTriggersRLRotation();
bool testDeleteNodeWithOneChildTriggersLRRotation();
bool testDeleteNodeWithOneChildTriggersRRRotation();
bool testDeleteNodeWithOneChildTriggersLLRotation();
bool testDeleteNodeWithOneChildTriggersRLRotationAtRoot();
bool testDeleteNodeWithOneChildTriggersLRRotationAtRoot();
bool testDeleteNodeRightOfParentWithOneChildTriggersLLRotationAtRoot();
bool testDeleteNodeLeftOfParentWithOneChildTriggersLLRotationAtRoot();
bool testDeleteNodeLeftOfParentWithOneChild();
bool testDeleteNodeRightOfParentWithOneChild();
bool testDeleteLeafNode();
bool testDeleteLeafTriggersRRRotationAtRoot();
bool testDeleteLeafTriggersLLRotationAtRoot();
bool testDeleteLeafNodeTriggersLLRotationOnParent();
bool testDeleteLeafNodeTriggersLRRotationOnParent();
bool testDeleteLeafNodeTriggersRRRotationOnParent();
bool testDeleteLeafNodeTriggersRLRotationOnParent();

/*
    Root Tests
*/

bool testDeleteRootSuccessorParentBecomesUnbalanced();
bool testDeleteRootImmediateRightSuccessorBecomesUnbalanced();
bool testDeleteRootDeepSuccessorWithRightChild();
bool testDeleteRootDeepSuccessorWithNoChild();
bool testDeleteRootImmediateRightSuccessorWithSubtree();
bool testDeleteEmptyTree();
bool testDeleteRootWithNoChildren();
bool testDeleteRootWithRightChild();
bool testDeleteRootWithLeftChild();
bool testDeleteRootWithTwoChildrenOnly();

/*
    Stress Tests
*/

bool testDeleteLargeNumberOfNodesRandomly();
bool testDeleteHalfTheNodesInsertedWithIdenticalVruntimes();
bool testDeleteNodesWithIdenticalVruntimes();
bool testDeleteHalfTheNodesInserted();
bool testDeleteAllNodesReverseOrderOfInsertion();
bool testDeleteAllNodesSameOrderOfInsertion();