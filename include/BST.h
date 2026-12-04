#pragma once

#include "job.h"
#include <vector>
#include <memory>
#include <iostream>

// CFS determines the weight; the tree accounts for the weights of the runnable set.

class Node
{
private:
    Job *job;
    unsigned int vruntime;
    unsigned int weight;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;
    Node *parent;

public:
    explicit Node(Job *job, unsigned int weight);
    std::unique_ptr<Node> &getLeftOwner();
    std::unique_ptr<Node> &getRightOwner();
    Node *getLeft() const;
    Node *getRight() const;
    Node *getParent() const;
    void setParent(Node *parent);
    void setLeft(std::unique_ptr<Node> node);
    void setRight(std::unique_ptr<Node> node);
    unsigned int getWeight() const;
    unsigned int getvruntime() const;
    unsigned int getJobId() const;
    Job *getJob() const;
};

enum class Direction
{
    LEFT,
    RIGHT
};

enum class Rotation
{
    LL,
    LR,
    RR,
    RL
};

class BST
{
private:
    std::unique_ptr<Node> root;
    unsigned int totalWeight;
    std::size_t size;

    void DFS(std::vector<std::pair<unsigned int, unsigned int>> &vruntimes, const Node *node) const;
    Direction compare(const Job *job, const Node *currNode) const;
    Rotation rotation(const Node *node, const int factor) const;
    void rightRotation(Node *node, const Rotation &type);
    void leftRotation(Node *node, const Rotation &type);
    std::pair<Node *, Node *> findSuccessor(const Node *target);
    int height(const Node *node) const;
    int balanceFactor(const Node *node) const;
    void balanceTree(Node *node);

public:
    BST();
    const Node *getRoot() const;
    void insert(Job *job, const unsigned int weight);
    bool remove(const Job *job);
    Job *min() const;
    std::size_t treeSize() const;
    unsigned int getTotalWeight() const;
    std::vector<std::pair<unsigned int, unsigned int>> inOrder() const;
};