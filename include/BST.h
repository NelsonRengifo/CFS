#pragma once

#include "Process.h"

#include <vector>
#include <memory>
#include <iostream>

class Node
{
private:
    Process *pptr;
    int vruntime;
    int weight;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;
    Node *parent;

public:
    explicit Node(Process *process, int weight);

    std::unique_ptr<Node> &getLeftOwner();
    std::unique_ptr<Node> &getRightOwner();
    Node *getLeft() const;
    Node *getRight() const;
    Node *getParent() const;
    void setParent(Node *parent);
    void setLeft(std::unique_ptr<Node> node);
    void setRight(std::unique_ptr<Node> node);
    int getWeight() const;
    int getvruntime() const;
    int getProcessId() const;
    Process *getProcess() const;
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
    int totalWeight;
    std::size_t size;
    Node *min;

    void DFS(std::vector<std::pair<int, int>> &vruntimes, const Node *node) const;
    Direction compare(const Process *process, const Node *currNode) const;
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
    void insert(Process *process);
    bool remove(const Process *process);
    std::size_t getSize() const;
    int getTotalWeight() const;
    std::vector<std::pair<int, int>> inOrder() const;
    bool contains(const Process *pptr) const;
    Process *getMin() const;
};