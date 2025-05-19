//
// Created by Arias Arevalo, Carlos on 3/21/25.
//

#ifndef VERSE_H
#define VERSE_H

#include "bible_tree_node.h"

#include <string>
#include <iostream>
using std::string;
using std::ostream;
using std::istream;

class Verse final : public BibleTreeNode {
    string _text;
    unsigned short int _number;
public:
    Verse(const string & text, unsigned short int number);
    string GetText() const;
    unsigned short int GetNumber() const;
    virtual string ToString() const override;
    // How cool would it be to have a vector here to parallel verses!
};



#endif //VERSE_H
