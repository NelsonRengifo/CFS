#include "BST.h"

Node::Node(Process *pptr, int weight) : pptr(pptr), vruntime(pptr->getvruntime()), weight(weight), left(nullptr), right(nullptr), parent(nullptr) {}

void Node::setParent(Node *parent)
{
    this->parent = parent;
}

Node *Node::getParent() const
{
    return this->parent;
}

void Node::setLeft(std::unique_ptr<Node> node)
{
    this->left = std::move(node);
}

Node *Node::getLeft() const
{
    return left.get();
}

void Node::setRight(std::unique_ptr<Node> node)
{
    this->right = std::move(node);
}

Node *Node::getRight() const
{
    return right.get();
}

int Node::getWeight() const
{
    return weight;
}

int Node::getvruntime() const
{
    return vruntime;
}

int Node::getProcessId() const
{
    return pptr->getPID();
}

Process *Node::getProcess() const
{
    return pptr;
}

std::unique_ptr<Node> &Node::getLeftOwner()
{
    return left;
}

std::unique_ptr<Node> &Node::getRightOwner()
{
    return right;
}

BST::BST() : root(nullptr), totalWeight(0), size(0), min(nullptr) {}

int BST::height(const Node *node) const
{
    if (!node)
    {
        return -1;
    }

    return 1 + std::max(height(node->getLeft()), height(node->getRight()));
}

int BST::balanceFactor(const Node *node) const
{
    return height(node->getLeft()) - height(node->getRight());
}

Direction BST::compare(const Process *pptr, const Node *currNode) const
{
    if (pptr->getvruntime() < currNode->getvruntime())
    {
        return Direction::LEFT;
    }

    else if (pptr->getvruntime() > currNode->getvruntime())
    {
        return Direction::RIGHT;
    }

    else
    {
        if (pptr->getPID() < currNode->getProcessId())
        {
            return Direction::LEFT;
        }

        else
        {
            return Direction::RIGHT;
        }
    }
}

void BST::insert(Process *pptr)
{
    std::unique_ptr<Node> node = std::make_unique<Node>(pptr, pptr->getWeight());

    totalWeight += node->getWeight();
    ++size;

    if (!root)
    {
        root = std::move(node);
        min = root.get();
        return;
    }

    Node *curr = root.get();
    Node *parent = nullptr;

    while (curr != nullptr)
    {
        parent = curr;

        Direction direction = compare(node->getProcess(), curr);

        if (direction == Direction::LEFT)
        {
            curr = curr->getLeft();
        }

        else
        {
            curr = curr->getRight();
        }
    }

    Direction direction = compare(node->getProcess(), parent);

    // Use parent to obtain curr node again (currently nullptr)
    if (direction == Direction::LEFT)
    {
        parent->setLeft(std::move(node));
        curr = parent->getLeft();
        curr->setParent(parent);
    }

    else
    {
        parent->setRight(std::move(node));
        curr = parent->getRight();
        curr->setParent(parent);
    }

    balanceTree(curr);

    if (min->getLeft())
    {
        min = min->getLeft();
    }
}

// RR or RL rotation
void BST::leftRotation(Node *node, const Rotation &type)
{
    if (type == Rotation::RL) // Prep for RR rotation
    {
        std::unique_ptr<Node> promoted = std::move(node->getRight()->getLeftOwner());
        promoted->setParent(node);

        if (promoted->getRight())
        {
            promoted->getRight()->setParent(node->getRight());
            node->getRight()->setLeft(std::move(promoted->getRightOwner()));
        }

        promoted->setRight(std::move(node->getRightOwner()));
        promoted->getRight()->setParent(promoted.get());
        node->setRight(std::move(promoted));
    }

    if (!node->getParent()) // rotation around root
    {
        std::unique_ptr<Node> pivot = std::move(root);
        pivot->setParent(pivot->getRight());
        root = std::move(pivot->getRightOwner());
        root->setParent(nullptr);

        if (root->getLeft())
        {
            root->getLeft()->setParent(pivot.get());
            pivot->setRight(std::move(root->getLeftOwner()));
        }

        root->setLeft(std::move(pivot));
    }

    else // rotation deep in tree
    {
        if (node->getParent()->getLeft() == node) // pivot is to the left of its parent
        {
            Node *pivotParent = node->getParent();
            std::unique_ptr<Node> pivot = std::move(pivotParent->getLeftOwner());
            std::unique_ptr<Node> promoted = std::move(pivot->getRightOwner());
            pivot->setParent(promoted.get());
            promoted->setParent(pivotParent);

            if (promoted->getLeft())
            {
                promoted->getLeft()->setParent(pivot.get());
                pivot->setRight(std::move(promoted->getLeftOwner()));
            }

            pivotParent->setLeft(std::move(promoted));
            pivotParent->getLeft()->setLeft(std::move(pivot));
        }

        else // pivot is to the right of its parent
        {
            Node *pivotParent = node->getParent();
            std::unique_ptr<Node> pivot = std::move(pivotParent->getRightOwner());
            std::unique_ptr<Node> promoted = std::move(pivot->getRightOwner());
            pivot->setParent(promoted.get());
            promoted->setParent(pivotParent);

            if (promoted->getLeft())
            {
                promoted->getLeft()->setParent(pivot.get());
                pivot->setRight(std::move(promoted->getLeftOwner()));
            }

            pivotParent->setRight(std::move(promoted));
            pivotParent->getRight()->setLeft(std::move(pivot));
        }
    }
}

// LL or LR rotation
void BST::rightRotation(Node *node, const Rotation &type)
{
    if (type == Rotation::LR) // Prep for LL rotation
    {
        std::unique_ptr<Node> promoted = std::move(node->getLeft()->getRightOwner());
        promoted->setParent(node);

        if (promoted->getLeft())
        {
            promoted->getLeft()->setParent(node->getLeft());
            node->getLeft()->setRight(std::move(promoted->getLeftOwner()));
        }

        promoted->setLeft(std::move(node->getLeftOwner()));
        promoted->getLeft()->setParent(promoted.get());
        node->setLeft(std::move(promoted));
    }

    if (!node->getParent()) // rotation around root
    {
        std::unique_ptr<Node> pivot = std::move(root);
        pivot->setParent(pivot->getLeft());
        root = std::move(pivot->getLeftOwner());
        root->setParent(nullptr);

        if (root->getRight())
        {
            root->getRight()->setParent(pivot.get());
            pivot->setLeft(std::move(root->getRightOwner()));
        }

        root->setRight(std::move(pivot));
    }

    else // rotation deep in tree
    {
        if (node->getParent()->getLeft() == node) // pivot is to the left of its parent
        {
            Node *pivotParent = node->getParent();
            std::unique_ptr<Node> pivot = std::move(pivotParent->getLeftOwner());
            std::unique_ptr<Node> promoted = std::move(pivot->getLeftOwner());
            pivot->setParent(promoted.get());
            promoted->setParent(pivotParent);

            if (promoted->getRight())
            {
                promoted->getRight()->setParent(pivot.get());
                pivot->setLeft(std::move(promoted->getRightOwner()));
            }

            pivotParent->setLeft(std::move(promoted));
            pivotParent->getLeft()->setRight(std::move(pivot));
        }

        else // pivot is to the right of its parent
        {
            Node *pivotParent = node->getParent();
            std::unique_ptr<Node> pivot = std::move(pivotParent->getRightOwner());
            std::unique_ptr<Node> promoted = std::move(pivot->getLeftOwner());
            pivot->setParent(promoted.get());
            promoted->setParent(pivotParent);

            if (promoted->getRight())
            {
                promoted->getRight()->setParent(pivot.get());
                pivot->setLeft(std::move(promoted->getRightOwner()));
            }

            pivotParent->setRight(std::move(promoted));
            pivotParent->getRight()->setRight(std::move(pivot));
        }
    }
}

Rotation BST::rotation(const Node *node, const int factor) const
{
    // left heavy
    if (factor > 1)
    {
        int childFactor = balanceFactor(node->getLeft());

        if (childFactor >= 0)
        {
            return Rotation::LL;
        }

        return Rotation::LR;
    }

    // right heavy
    else
    {
        int childFactor = balanceFactor(node->getRight());

        if (childFactor <= 0)
        {
            return Rotation::RR;
        }

        return Rotation::RL;
    }
}

bool BST::remove(const Process *pptr)
{

    // 3 CASES: LEAF NODE, ONE CHILD, TWO CHILDREN (SUCCESSOR)

    if (!root)
    {
        return false;
    }

    /* Track new min */

    if (min == nullptr)
    {
        throw std::logic_error("dereferencing min while null");
    }

    if (min->getProcess() == pptr)
    {
        if (min->getRight())
        {
            min = min->getRight();
        }

        else
        {
            min = min->getParent();
        }
    }

    Node *curr = root.get();
    Node *parent = nullptr;

    while (curr && curr->getProcess() != pptr)
    {
        parent = curr;

        Direction direction = compare(pptr, curr);

        if (direction == Direction::LEFT)
        {
            curr = curr->getLeft();
        }

        else
        {
            curr = curr->getRight();
        }
    }

    if (!curr) // Process NOT FOUND
    {
        return false;
    }

    totalWeight -= curr->getWeight();
    --size;

    if (!parent) // DEL ROOT
    {
        // LEAF CASE

        if (!curr->getLeft() && !curr->getRight())
        {
            root.reset();
        }

        // ONE CHILD

        else if (curr->getLeft() && !curr->getRight())
        {
            root = (std::move(curr->getLeftOwner()));
            root->setParent(nullptr);
            balanceTree(root.get());
        }

        else if (curr->getRight() && !curr->getLeft())
        {
            root = (std::move(curr->getRightOwner()));
            root->setParent(nullptr);
            balanceTree(root.get());
        }

        // TWO CHILD CASE

        else
        {
            // IMMEDIATE RIGHT

            auto [successor, successorParent] = findSuccessor(curr);

            if (curr->getRight() == successor)
            {
                successor->setLeft(std::move(root->getLeftOwner()));
                successor->getLeft()->setParent(successor);
                root = std::move(root->getRightOwner());
                root->setParent(nullptr);
            }

            // SUCCESSOR NO CHILDREN

            else if (!successor->getLeft() && !successor->getRight())
            {
                successor->setRight(std::move(root->getRightOwner()));
                successor->setLeft(std::move(root->getLeftOwner()));
                successor->getLeft()->setParent(successor);
                successor->getRight()->setParent(successor);
                root = std::move(successorParent->getLeftOwner());
                root->setParent(nullptr);
            }

            // SUCCESSOR HAS RIGHT CHILD

            else
            {
                std::unique_ptr<Node> successor = std::move(successorParent->getLeftOwner());
                successorParent->setLeft(std::move(successor->getRightOwner()));
                successorParent->getLeft()->setParent(successorParent);
                successor->setRight(std::move(root->getRightOwner()));
                successor->setLeft(std::move(root->getLeftOwner()));
                successor->getLeft()->setParent(successor.get());
                successor->getRight()->setParent(successor.get());
                root = std::move(successor);
                root->setParent(nullptr);
            }

            balanceTree(successorParent);
        }
    }

    else // DEL DEEP IN TREE
    {
        // LEAF CASE

        if (!curr->getLeft() && !curr->getRight())
        {
            if (parent->getLeft() == curr)
            {
                parent->setLeft(nullptr);
            }

            else
            {
                parent->setRight(nullptr);
            }

            balanceTree(parent);
        }

        // ONE CHILD CASE

        else if (curr->getLeft() && !curr->getRight())
        {
            curr->getLeft()->setParent(parent);

            if (parent->getLeft() == curr)
            {
                parent->setLeft(std::move(curr->getLeftOwner()));
            }

            else
            {
                parent->setRight(std::move(curr->getLeftOwner()));
            }

            balanceTree(parent);
        }

        else if (!curr->getLeft() && curr->getRight())
        {
            curr->getRight()->setParent(parent);

            if (parent->getLeft() == curr)
            {
                parent->setLeft(std::move(curr->getRightOwner()));
            }

            else
            {
                parent->setRight(std::move(curr->getRightOwner()));
            }

            balanceTree(parent);
        }

        // TWO CHILD CASE

        else
        {
            auto [successor, successorParent] = findSuccessor(curr);

            // IMMEDIATE RIGHT

            if (curr->getRight() == successor)
            {
                curr->getLeft()->setParent(successor);

                std::unique_ptr<Node> successor = std::move(curr->getRightOwner());

                successor->setLeft(std::move(curr->getLeftOwner()));
                successor->setParent(parent);

                if (parent->getRight() == curr)
                {
                    parent->setRight(std::move(successor));
                }

                else
                {
                    parent->setLeft(std::move(successor));
                }
            }

            // SUCCESSOR NO CHILDREN

            else if (!successor->getLeft() && !successor->getRight())
            {
                curr->getLeft()->setParent(successor);
                curr->getRight()->setParent(successor);

                std::unique_ptr<Node> successor = std::move(successorParent->getLeftOwner());

                successor->setLeft(std::move(curr->getLeftOwner()));
                successor->setRight(std::move(curr->getRightOwner()));
                successor->setParent(parent);

                if (parent->getRight() == curr)
                {
                    parent->setRight(std::move(successor));
                }

                else
                {
                    parent->setLeft(std::move(successor));
                }
            }

            // SUCCESSOR HAS RIGHT CHILD

            else
            {
                curr->getLeft()->setParent(successor);
                curr->getRight()->setParent(successor);

                std::unique_ptr<Node> successorChild = std::move(successor->getRightOwner());
                std::unique_ptr<Node> successor = std::move(successorParent->getLeftOwner());

                successor->setLeft(std::move(curr->getLeftOwner()));
                successor->setRight(std::move(curr->getRightOwner()));
                successor->setParent(parent);

                if (parent->getRight() == curr)
                {
                    parent->setRight(std::move(successor));
                }

                else
                {
                    parent->setLeft(std::move(successor));
                }

                successorChild->setParent(successorParent);
                successorParent->setLeft(std::move(successorChild));
            }

            balanceTree(successorParent);
        }
    }

    return true;
}

std::vector<std::pair<int, int>> BST::inOrder() const
{
    std::vector<std::pair<int, int>> vruntimes;
    DFS(vruntimes, root.get());
    return vruntimes;
}

void BST::DFS(std::vector<std::pair<int, int>> &vruntimes, const Node *node) const
{
    // LEFT -> ROOT -> RIGHT

    if (!node)
    {
        return;
    }

    DFS(vruntimes, node->getLeft());
    vruntimes.push_back({node->getProcessId(), node->getvruntime()});
    DFS(vruntimes, node->getRight());
}

int BST::getTotalWeight() const
{
    return totalWeight;
}

std::pair<Node *, Node *> BST::findSuccessor(const Node *target)
{
    Node *successorParent = target->getRight();
    Node *successor = successorParent;

    while (successor && successor->getLeft())
    {
        successorParent = successor;
        successor = successor->getLeft();
    }

    return std::make_pair(successor, successorParent);
}

const Node *BST::getRoot() const
{
    return root.get();
}

void BST::balanceTree(Node *node)
{
    while (node != nullptr)
    {
        int factor = balanceFactor(node);

        if (factor < -1 || factor > 1)
        {
            Rotation type = rotation(node, factor);

            if (type == Rotation::LL || type == Rotation::LR)
            {
                rightRotation(node, type);
            }

            if (type == Rotation::RR || type == Rotation::RL)
            {
                leftRotation(node, type);
            }
        }

        node = node->getParent();
    }
}

bool BST::contains(const Process *pptr) const
{
    const Node *root = getRoot();

    while (root)
    {
        if (root->getvruntime() == pptr->getvruntime() && root->getProcessId() == pptr->getPID())
        {
            return true;
        }

        Direction dir = compare(pptr, root);

        if (dir == Direction::LEFT)
        {
            root = root->getLeft();
        }

        else
        {
            root = root->getRight();
        }
    }

    return false;
}

Process *BST::getMin() const
{
    if (min)
    {
        return min->getProcess();
    }

    return nullptr;
}

std::size_t BST::getSize() const
{
    return size;
}