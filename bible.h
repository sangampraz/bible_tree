//
// Created by Arias Arevalo, Carlos on 3/24/25.
//

#ifndef BIBLE_H
#define BIBLE_H
#include "bible_tree_node.h"

#include <iostream>
#include <string>

#include "verse.h"
using std::ostream;
using std::istream;
using std::string;

class Bible {
    BibleTreeNode* _root;
    string _bibleTranslation;
public:
    Bible(istream& input, const string& translation);
    ~Bible();
    void PreOrderTraversal(ostream& output)const;
    vector<Verse*> Query(const string& query)const;
    ostream& CreateHTML(ostream& output)const;
};

//#define EXTRA_CREDIT

#endif //BIBLE_H
