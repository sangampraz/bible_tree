//
// Created by Arias Arevalo, Carlos on 3/21/25.
//

#ifndef BIBLETREENODE_H
#define BIBLETREENODE_H

#include <vector>
#include <string>
using std::vector;
using std::string;

class BibleTreeNode {
protected:
    vector<BibleTreeNode*> _children;
    BibleTreeNode* _parent;
private:
    BibleTreeNode(const BibleTreeNode& other);
    BibleTreeNode& operator=(const BibleTreeNode& rhs);
public:
    BibleTreeNode();
    virtual ~BibleTreeNode();
    virtual string ToString()const;
    BibleTreeNode* GetParent()const;
    unsigned int GetChildCount()const;
    BibleTreeNode* GetChild(unsigned int index)const;
    void AddChild(BibleTreeNode* child);
    void SetParent(BibleTreeNode* parent);
    bool IsRoot()const;
};



#endif //BIBLETREENODE_H
