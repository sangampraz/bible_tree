//
// Created by Arias Arevalo, Carlos on 3/21/25.
//

#ifndef CHAPTER_H
#define CHAPTER_H

#include "bible_tree_node.h"
#include "verse.h"

class Chapter final : public BibleTreeNode{
    unsigned short int _number;
public:
    explicit Chapter(unsigned short int number);
    string ToString()const override;
    unsigned short int GetNumber()const;
    void AddVerse(Verse* verse);
};



#endif //CHAPTER_H
