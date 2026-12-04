// =====================================================================
//  DATA STRUCTURE: BINARY SEARCH TREE
//  Used for : campus events, the key is the Event ID
//  Idea     : smaller IDs go to the left, bigger IDs go to the right
//  Time     : insert / search / delete O(h)  (h = height, about log n if balanced)
//             inorder traversal O(n) - gives the events sorted by ID
// =====================================================================

#ifndef BST_H
#define BST_H

const int MAX_EVENTS = 200;

struct Event
{
    int id;             // key of the tree
    char name[40];
    char date[20];
    char venue[40];
};

struct BSTNode
{
    Event data;
    BSTNode* left;      // events with a smaller ID
    BSTNode* right;     // events with a bigger ID
};

class BST
{
private:
    BSTNode* root;
    int eventCount;

    BSTNode* insertIntoSubtree(BSTNode* subtree, const Event& newEvent);
    BSTNode* deleteFromSubtree(BSTNode* subtree, int id, bool& wasDeleted);
    BSTNode* findSmallestNode(BSTNode* subtree);
    void deleteAllNodes(BSTNode* subtree);
    void fillInorder(BSTNode* subtree, Event* list, int& filled, int maxCount);

public:
    BST();
    ~BST();

    bool insert(const Event& newEvent);                     // false if the ID exists or the tree is full
    Event* search(int id, int* comparisons = nullptr);      // nullptr if not found
    bool remove(int id);                                    // false if not found

    int inorderToArray(Event* list, int maxCount);          // sorted by ID, returns how many were copied
    int getEventCount() const;
    BSTNode* getRoot() const;                               // the GUI uses it to draw the tree
};

#endif
