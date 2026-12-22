#include "../../include/run.h"
#include "../../include/removeSuite.h"
#include "../../include/insertSuite.h"

#include <iostream>

// Add new tests here
std::unordered_map<std::string, Test> Runner::tests = {
    {"testNonExistingNodeIsNotFound", {"testNonExistingNodeIsNotFound", testNonExistingNodeIsNotFound}},
    {"testExistingNodeIsFound", {"testExistingNodeIsFound", testExistingNodeIsFound}},
    {"testMultipleInsertionsWithIdenticalVruntimesMaintainsMin", {"testMultipleInsertionsWithIdenticalVruntimesMaintainsMin", testMultipleInsertionsWithIdenticalVruntimesMaintainsMin}},
    {"testMultipleInsertionsInAscendingOrderMaintainMin", {"testMultipleInsertionsInAscendingOrderMaintainMin", testMultipleInsertionsInAscendingOrderMaintainMin}},
    {"testMultipleInsertionsInDescendingOrderUpdatesMin", {"testMultipleInsertionsInDescendingOrderUpdatesMin", testMultipleInsertionsInDescendingOrderUpdatesMin}},
    {"testDeleteMinDeepInTreeWithChild", {"testDeleteMinDeepInTreeWithChild", testDeleteMinDeepInTreeWithChild}},
    {"testDeleteMinDeepInTree", {"testDeleteMinDeepInTree", testDeleteMinDeepInTree}},
    {"testDeleteMinWhenMinIsRoot", {"testDeleteMinWhenMinIsRoot", testDeleteMinWhenMinIsRoot}},
    {"testDeleteLargeNumberOfNodesRandomly", {"testDeleteLargeNumberOfNodesRandomly", testDeleteLargeNumberOfNodesRandomly}},
    {"testDeleteHalfTheNodesInsertedWithIdenticalVruntimes", {"testDeleteHalfTheNodesInsertedWithIdenticalVruntimes", testDeleteHalfTheNodesInsertedWithIdenticalVruntimes}},
    {"testDeleteNodesWithIdenticalVruntimes", {"testDeleteNodesWithIdenticalVruntimes", testDeleteNodesWithIdenticalVruntimes}},
    {"testDeleteHalfTheNodesInserted", {"testDeleteHalfTheNodesInserted", testDeleteHalfTheNodesInserted}},
    {"testDeleteAllNodesReverseOrderOfInsertion", {"testDeleteAllNodesReverseOrderOfInsertion", testDeleteAllNodesReverseOrderOfInsertion}},
    {"testDeleteAllNodesSameOrderOfInsertion", {"testDeleteAllNodesSameOrderOfInsertion", testDeleteAllNodesSameOrderOfInsertion}},
    {"testDeleteNodeSuccessorDeepLeftHasChild", {"testDeleteNodeSuccessorDeepLeftHasChild", testDeleteNodeSuccessorDeepLeftHasChild}},
    {"testDeleteNodeSuccessorDeepLeftNoChild", {"testDeleteNodeSuccessorDeepLeftNoChild", testDeleteNodeSuccessorDeepLeftNoChild}},
    {"testDeleteNodeSuccessorImmediateRightTriggersRRAtRoot", {"testDeleteNodeSuccessorImmediateRightTriggersRRAtRoot", testDeleteNodeSuccessorImmediateRightTriggersRRAtRoot}},
    {"testDeleteNodeSuccessorImmediateRightTriggersLLAtRoot", {"testDeleteNodeSuccessorImmediateRightTriggersLLAtRoot", testDeleteNodeSuccessorImmediateRightTriggersLLAtRoot}},
    {"testDeleteNodeSuccessorImmediateRight", {"testDeleteNodeSuccessorImmediateRight", testDeleteNodeSuccessorImmediateRight}},
    {"testDeleteNodeWithOneChildTriggersRLRotation", {"testDeleteNodeWithOneChildTriggersRLRotation", testDeleteNodeWithOneChildTriggersRLRotation}},
    {"testDeleteNodeWithOneChildTriggersLRRotation", {"testDeleteNodeWithOneChildTriggersLRRotation", testDeleteNodeWithOneChildTriggersLRRotation}},
    {"testDeleteNodeWithOneChildTriggersRRRotation", {"testDeleteNodeWithOneChildTriggersRRRotation", testDeleteNodeWithOneChildTriggersRRRotation}},
    {"testDeleteNodeWithOneChildTriggersLLRotation", {"testDeleteNodeWithOneChildTriggersLLRotation", testDeleteNodeWithOneChildTriggersLLRotation}},
    {"testDeleteNodeWithOneChildTriggersRLRotationAtRoot", {"testDeleteNodeWithOneChildTriggersRLRotationAtRoot", testDeleteNodeWithOneChildTriggersRLRotationAtRoot}},
    {"testDeleteNodeWithOneChildTriggersLRRotationAtRoot", {"testDeleteNodeWithOneChildTriggersLRRotationAtRoot", testDeleteNodeWithOneChildTriggersLRRotationAtRoot}},
    {"testDeleteLeafTriggersRRRotationAtRoot", {"testDeleteLeafTriggersRRRotationAtRoot", testDeleteLeafTriggersRRRotationAtRoot}},
    {"testDeleteLeafTriggersLLRotationAtRoot", {"testDeleteLeafTriggersLLRotationAtRoot", testDeleteLeafTriggersLLRotationAtRoot}},
    {"testDeleteNodeRightOfParentWithOneChildTriggersLLRotationAtRoot", {"testDeleteNodeRightOfParentWithOneChildTriggersLLRotationAtRoot", testDeleteNodeRightOfParentWithOneChildTriggersLLRotationAtRoot}},
    {"testDeleteNodeLeftOfParentWithOneChildTriggersLLRotationAtRoot", {"testDeleteNodeLeftOfParentWithOneChildTriggersLLRotationAtRoot", testDeleteNodeLeftOfParentWithOneChildTriggersLLRotationAtRoot}},
    {"testDeleteNodeRightOfParentWithOneChild", {"testDeleteNodeRightOfParentWithOneChild", testDeleteNodeRightOfParentWithOneChild}},
    {"testDeleteNodeLeftOfParentWithOneChild", {"testDeleteNodeLeftOfParentWithOneChild", testDeleteNodeLeftOfParentWithOneChild}},
    {"testDeleteLeafNodeTriggersRLRotationOnParent", {"testDeleteLeafNodeTriggersRLRotationOnParent", testDeleteLeafNodeTriggersRLRotationOnParent}},
    {"testDeleteLeafNodeTriggersLRRotationOnParent", {"testDeleteLeafNodeTriggersLRRotationOnParent", testDeleteLeafNodeTriggersLRRotationOnParent}},
    {"testDeleteLeafNodeTriggersRRRotationOnParent", {"testDeleteLeafNodeTriggersRRRotationOnParent", testDeleteLeafNodeTriggersRRRotationOnParent}},
    {"testDeleteLeafNodeTriggersLLRotationOnParent", {"testDeleteLeafNodeTriggersLLRotationOnParent", testDeleteLeafNodeTriggersLLRotationOnParent}},
    {"testDeleteLeafNode", {"testDeleteLeafNode", testDeleteLeafNode}},
    {"testDeleteRootSuccessorParentBecomesUnbalanced", {"testDeleteRootSuccessorParentBecomesUnbalanced", testDeleteRootSuccessorParentBecomesUnbalanced}},
    {"testDeleteRootImmediateRightSuccessorBecomesUnbalanced", {"testDeleteRootImmediateRightSuccessorBecomesUnbalanced", testDeleteRootImmediateRightSuccessorBecomesUnbalanced}},
    {"testDeleteRootDeepSuccessorWithRightChild", {"testDeleteRootDeepSuccessorWithRightChild", testDeleteRootDeepSuccessorWithRightChild}},
    {"testDeleteRootDeepSuccessorWithNoChild", {"testDeleteRootDeepSuccessorWithNoChild", testDeleteRootDeepSuccessorWithNoChild}},
    {"testDeleteRootImmediateRightSuccessorWithSubtree", {"testDeleteRootImmediateRightSuccessorWithSubtree", testDeleteRootImmediateRightSuccessorWithSubtree}},
    {"testDeleteRootWithTwoChildrenOnly", {"testDeleteRootWithTwoChildrenOnly", testDeleteRootWithTwoChildrenOnly}},
    {"testDeleteRootWithLeftChild", {"testDeleteRootWithLeftChild", testDeleteRootWithLeftChild}},
    {"testDeleteRootWithRightChild", {"testDeleteRootWithRightChild", testDeleteRootWithRightChild}},
    {"testDeleteRootWithNoChildren", {"testDeleteRootWithNoChildren", testDeleteRootWithNoChildren}},
    {"testDeleteEmptyTree", {"testDeleteEmptyTree", testDeleteEmptyTree}},
    {"testInsertLargeNumberOfNodesSameVruntime", {"testInsertLargeNumberOfNodesSameVruntime", testInsertLargeNumberOfNodesSameVruntime}},
    {"testInsertLargeNumberOfNodesRandomVruntime", {"testInsertLargeNumberOfNodesRandomVruntime", testInsertLargeNumberOfNodesRandomVruntime}},
    {"testRLRotationDeepInTreeWithLeftSubtree", {"testRLRotationDeepInTreeWithLeftSubtree", testRLRotationDeepInTreeWithLeftSubtree}},
    {"testRLRotationDeepInTreeWithRightSubtree", {"testRLRotationDeepInTreeWithRightSubtree", testRLRotationDeepInTreeWithRightSubtree}},
    {"testLRRotationAtRootWithRightSubtree", {"testLRRotationAtRootWithRightSubtree", testLRRotationAtRootWithRightSubtree}},
    {"testRLRotationAtRootWithLeftSubtree", {"testRLRotationAtRootWithLeftSubtree", testRLRotationAtRootWithLeftSubtree}},
    {"testRLRotationAtRootWithRightSubtree", {"testRLRotationAtRootWithRightSubtree", testRLRotationAtRootWithRightSubtree}},
    {"testRLRotationDeepInTree", {"testRLRotationDeepInTree", testRLRotationDeepInTree}},
    {"testRLRotationAtRoot", {"testRLRotationAtRoot", testRLRotationAtRoot}},
    {"testLRRotationDeepInTreeWithRightSubtree", {"testLRRotationDeepInTreeWithRightSubtree", testLRRotationDeepInTreeWithRightSubtree}},
    {"testLRRotationDeepInTreeWithLeftSubtree", {"testLRRotationDeepInTreeWithLeftSubtree", testLRRotationDeepInTreeWithLeftSubtree}},
    {"testLRRotationAtRootWithLeftSubtree", {"testLRRotationAtRootWithLeftSubtree", testLRRotationAtRootWithLeftSubtree}},
    {"testLRRotationDeepInTree", {"testLRRotationDeepInTree", testLRRotationDeepInTree}},
    {"testLRRotationAtRoot", {"testLRRotationAtRoot", testLRRotationAtRoot}},
    {"testInsertMaintainsAVLBalance", {"testInsertMaintainsAVLBalance", testInsertMaintainsAVLBalance}},
    {"testInsertMaintainsParentPointers", {"testInsertMaintainsParentPointers", testInsertMaintainsParentPointers}},
    {"testInsertDuplicateVruntime", {"testInsertDuplicateVruntime", testInsertDuplicateVruntime}},
    {"testRRRotationDeepInTreeLeftOfParentWithSubtree", {"testRRRotationDeepInTreeLeftOfParentWithSubtree", testRRRotationDeepInTreeLeftOfParentWithSubtree}},
    {"testRRRotationDeepInTreeRightOfParentWithSubtree", {"testRRRotationDeepInTreeRightOfParentWithSubtree", testRRRotationDeepInTreeRightOfParentWithSubtree}},
    {"testLLRotationDeepInTreeRightOfParentWithSubtree", {"testLLRotationDeepInTreeRightOfParentWithSubtree", testLLRotationDeepInTreeRightOfParentWithSubtree}},
    {"testLLRotationDeepInTreeLeftOfParentWithSubtree", {"testLLRotationDeepInTreeLeftOfParentWithSubtree", testLLRotationDeepInTreeLeftOfParentWithSubtree}},
    {"testRRRotationDeepInTreeLeftOfParent", {"testRRRotationDeepInTreeLeftOfParent", testRRRotationDeepInTreeLeftOfParent}},
    {"testRRRotationDeepInTreeRightOfParent", {"testRRRotationDeepInTreeRightOfParent", testRRRotationDeepInTreeRightOfParent}},
    {"testLLRotationDeepInTreeRightOfParent", {"testLLRotationDeepInTreeRightOfParent", testLLRotationDeepInTreeRightOfParent}},
    {"testLLRotationDeepInTreeLeftOfParent", {"testLLRotationDeepInTreeLeftOfParent", testLLRotationDeepInTreeLeftOfParent}},
    {"testRRRotationAtRootWithSubtree", {"testRRRotationAtRootWithSubtree", testRRRotationAtRootWithSubtree}},
    {"testLLRotationAtRootWithSubtree", {"testLLRotationAtRootWithSubtree", testLLRotationAtRootWithSubtree}},
    {"testRRRotationAtRoot", {"testRRRotationAtRoot", testRRRotationAtRoot}},
    {"testLLRotationAtRoot", {"testLLRotationAtRoot", testLLRotationAtRoot}},
    {"testInsertRightChild", {"testInsertRightChild", testInsertRightChild}},
    {"testInsertLeftChild", {"testInsertLeftChild", testInsertLeftChild}},
    {"testInsertIntoEmptyTree", {"testInsertIntoEmptyTree", testInsertIntoEmptyTree}}};

void Runner::run()
{
    for (auto &[key, test] : Runner::tests)
    {
        if (test.function())
        {
            Runner::passed++;
            test.passed = true;
        }

        else
        {
            Runner::failed++;
        }

        test.ran = true;
    }

    Runner::statistics();
};

void Runner::run(int argc, char *argv[])
{
    for (size_t i = 1; i < argc; ++i)
    {
        std::string argument = argv[i];

        if (Runner::tests.contains(argument))
        {
            Test &test = tests[argument];

            if (test.function())
            {
                Runner::passed++;
                test.passed = true;
            }

            else
            {
                Runner::failed++;
            }

            test.ran = true;
        }
    }

    Runner::statistics();
}

void Runner::statistics()
{
    for (auto &[key, test] : Runner::tests)
    {
        if (test.ran)
        {
            if (test.passed)
            {
                std::cout << "[PASSED] " << test.name << "\n";
            }

            else
            {
                std::cout << "[FAILED] " << test.name << "\n";
            }
        }
    }

    unsigned int total = Runner::passed + Runner::failed;

    std::cout << "\nPassed: " << Runner::passed << "\n"
              << "Failed: " << Runner::failed << "\n"
              << "Total: " << total << "\n";
}