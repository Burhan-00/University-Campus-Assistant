#include "BST.h"


BST::BST()
{
    root = nullptr;
    eventCount = 0;
}

BST::~BST()
{
    deleteAllNodes(root);
}

void BST::deleteAllNodes(BSTNode* subtree)
{
    if (subtree == nullptr)
    {
        return;
    }

    deleteAllNodes(subtree->left);
    deleteAllNodes(subtree->right);
    delete subtree;
}


bool BST::insert(const Event& newEvent)
{
    if (eventCount >= MAX_EVENTS)
    {
        return false;
    }
    if (search(newEvent.id) != nullptr)
    {
        return false;     
    }

    root = insertIntoSubtree(root, newEvent);
    eventCount++;
    return true;
}

BSTNode* BST::insertIntoSubtree(BSTNode* subtree, const Event& newEvent)
{
    if (subtree == nullptr)
    {
        BSTNode* newNode = new BSTNode;
        newNode->data = newEvent;
        newNode->left = nullptr;
        newNode->right = nullptr;
        return newNode;
    }

    if (newEvent.id < subtree->data.id)
    {
        subtree->left = insertIntoSubtree(subtree->left, newEvent);
    }
    else
    {
        subtree->right = insertIntoSubtree(subtree->right, newEvent);
    }

    return subtree;
}


Event* BST::search(int id, int* comparisons)
{
    if (comparisons != nullptr)
    {
        *comparisons = 0;
    }

    BSTNode* current = root;

    while (current != nullptr)
    {
        if (comparisons != nullptr)
        {
            (*comparisons)++;
        }

        if (id == current->data.id)
        {
            return &current->data;
        }

        if (id < current->data.id)
        {
            current = current->left;
        }
        else
        {
            current = current->right;
        }
    }

    return nullptr;
}

bool BST::remove(int id)
{
    bool wasDeleted = false;

    root = deleteFromSubtree(root, id, wasDeleted);
    if (wasDeleted)
    {
        eventCount--;
    }

    return wasDeleted;
}

BSTNode* BST::findSmallestNode(BSTNode* subtree)
{
    while (subtree->left != nullptr)
    {
        subtree = subtree->left;
    }

    return subtree;
}


BSTNode* BST::deleteFromSubtree(BSTNode* subtree, int id, bool& wasDeleted)
{
    if (subtree == nullptr)
    {
        return nullptr;
    }

    if (id < subtree->data.id)
    {
        subtree->left = deleteFromSubtree(subtree->left, id, wasDeleted);
        return subtree;
    }
    if (id > subtree->data.id)
    {
        subtree->right = deleteFromSubtree(subtree->right, id, wasDeleted);
        return subtree;
    }


    wasDeleted = true;

  
    if (subtree->left == nullptr)
    {
        BSTNode* rightChild = subtree->right;
        delete subtree;
        return rightChild;
    }


    if (subtree->right == nullptr)
    {
        BSTNode* leftChild = subtree->left;
        delete subtree;
        return leftChild;
    }

   
    BSTNode* successor = findSmallestNode(subtree->right);
    subtree->data = successor->data;
    subtree->right = deleteFromSubtree(subtree->right, successor->data.id, wasDeleted);
    return subtree;
}


int BST::inorderToArray(Event* list, int maxCount)
{
    int filled = 0;

    fillInorder(root, list, filled, maxCount);
    return filled;
}

void BST::fillInorder(BSTNode* subtree, Event* list, int& filled, int maxCount)
{
    if (subtree == nullptr || filled >= maxCount)
    {
        return;
    }

    fillInorder(subtree->left, list, filled, maxCount);

    if (filled < maxCount)
    {
        list[filled] = subtree->data;
        filled++;
    }

    fillInorder(subtree->right, list, filled, maxCount);
}

int BST::getEventCount() const
{
    return eventCount;
}

BSTNode* BST::getRoot() const
{
    return root;
}
