#include "../../include/run.h"

// Add new tests here
std::unordered_map<std::string, Test> Runner::tests = {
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