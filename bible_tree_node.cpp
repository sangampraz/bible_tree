#include "bible_tree_node.h"


/**
 * Default constructor for BibleTreeNode
 * Initializes the node with no parent
 * Children vector is automatically initialized empty
 */
BibleTreeNode::BibleTreeNode() : _parent(nullptr) {
}


/**
 * Copy constructor for BibleTreeNode
 * Left empty to prevent copying
 * 
 * @param other other node to copy 
 */
BibleTreeNode::BibleTreeNode(const BibleTreeNode& other) {  // Intentionally left blank to disable copy constructor
}


/**
 * Assignment operator for BibleTreeNode
 * Prevents assignment to avoid unintentional deep/shallow copying
 *
 * @param rhs other node assigned
 * @return return this
 */
BibleTreeNode& BibleTreeNode::operator=(const BibleTreeNode& rhs) {
    return *this;
}


/**
 * Destructor for BibleTreeNode
 * Recursively deallocates all children owned by this node
 * Ensures proper memory cleanup for the entire subtree
 */
BibleTreeNode::~BibleTreeNode() {
    for (unsigned int i = 0; i < _children.size(); i++) {
        delete _children[i];                                    //Deallocate each child
    }
}


/**
 * Returns a string representation of the node
 * Base class returns an empty string, derived classes override this
 *
 * @return an empty string by default
 */
string BibleTreeNode::ToString() const{
    return "";
}


/**
 * Returns a pointer to the parent node of this node
 *
 * @return a pointer to the parent, or nullptr if this is the root
 */
BibleTreeNode* BibleTreeNode::GetParent() const {
    return _parent;
}


/**
 * Returns the number of children this node currently has
 *
 * @return unsigned int indicating the number of children
 */
unsigned int BibleTreeNode::GetChildCount() const {
    return _children.size();
}


/**
 * Returns a pointer to the child node at the given index
 *
 * @param index the index of the desired child
 * @return pointer to the child node, or nullptr if the index if out of bound
 */
BibleTreeNode* BibleTreeNode::GetChild(unsigned int index) const {
    if (index < _children.size()) {
      return _children[index];
    }
    return nullptr;
}


/**
 * Adds a child node to this node's children vector
 * sets the child's parent to this node
 *
 * @param child a pointer to the child node to be added
 */
void BibleTreeNode::AddChild(BibleTreeNode* child) {
    if (child != nullptr) {
      _children.push_back(child);                                           // Store the child
      child->SetParent(this);                                               // Link back to this parent
    }
}


/**
 * Sets the parent node for this node
 * This is used internally when adding a child to another node
 *
 * @param parent a pointer to the new parent node
 */
void BibleTreeNode::SetParent(BibleTreeNode* parent) {
    _parent = parent;
}


/**
 * Determines if this node is the root of the tree
 *
 * @return true if the parent pointer is null; false otherwise
 */
bool BibleTreeNode::IsRoot() const {
    if (_parent != nullptr) {
      return false;
    }
    return true;
}