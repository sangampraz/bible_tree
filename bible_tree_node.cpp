#include "bible_tree_node.h"
#include <string>

BibleTreeNode::BibleTreeNode() : _parent(nullptr) {
}


BibleTreeNode::BibleTreeNode(const BibleTreeNode& other) {
}


BibleTreeNode& BibleTreeNode::operator=(const BibleTreeNode& rhs) {
    return *this;
}


BibleTreeNode::~BibleTreeNode() {
    for (unsigned int i = 0; i < _children.size(); ++i) {
        delete _children[i];
    }
}


string BibleTreeNode::ToString() const{
    return "";
}


BibleTreeNode* BibleTreeNode::GetParent() const {
    return _parent;
}


unsigned int BibleTreeNode::GetChildCount() const {
    return _children.size();
}


BibleTreeNode* BibleTreeNode::GetChild(unsigned int index) const {
    if (index >= _children.size()) {
      return nullptr;
    }
    return _children[index];
}


void BibleTreeNode::AddChild(BibleTreeNode* child) {
    if (child != nullptr) {
      _children.push_back(child);
      child->SetParent(this);
    }
}


void BibleTreeNode::SetParent(BibleTreeNode* parent) {
    _parent = parent;
}


bool BibleTreeNode::IsRoot() const {
    if (_parent == nullptr) {
      return true;
    }
    return false;
}