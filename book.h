//
// Created by Arias Arevalo, Carlos on 3/21/25.
//

#ifndef BOOK_H
#define BOOK_H

#include "bible_tree_node.h"
#include "chapter.h"

#include <set>
using std::set;

constexpr unsigned short int OT = 0;
constexpr unsigned short int NT = 1;

constexpr unsigned short int PENTATEUCH = 0;
constexpr unsigned short int HISTORICAL = 1;
constexpr unsigned short int BIBLICAL_NOVELLA = 2;
constexpr unsigned short int WISDOM = 3;
constexpr unsigned short int PROPHETIC = 4;
constexpr unsigned short int GOSPEL = 5;
constexpr unsigned short int PAULINE_LETTER = 6;
constexpr unsigned short int CATHOLIC_LETTER = 7;

const string TYPES[] = {"Old Testament", "New Testament"};
const string SECTIONS[] = {"Pentateuch", "Historical", "Biblical Novella", "Wisdom",
                            "Prophetic", "Gospel", "Pauline Letter", "Catholic Letter"};

const string BOOKS[] = {
    "Genesis", "Exodus", "Leviticus", "Numbers", "Deuteronomy",
    "Joshua", "Judges", "Ruth", "1 Samuel", "2 Samuel",
    "1 Kings", "2 Kings", "1 Chronicles", "2 Chronicles",
    "Ezra", "Nehemiah", "Tobit", "Judith", "Esther", "1 Maccabees", "2 Maccabees",
    "Job", "Psalms", "Proverbs", "Ecclesiastes", "Song of Songs", "Wisdom", "Sirach",
    "Isaiah", "Jeremiah", "Lamentations", "Baruch", "Ezekiel", "Daniel", "Hosea",
    "Joel", "Amos", "Obadiah", "Jonah", "Micah", "Nahum", "Habakkuk", "Zephaniah",
    "Haggai", "Zechariah","Malachi",
    "Matthew", "Mark", "Luke", "John", "Acts", "Romans", "1 Corinthians", "2 Corinthians",
    "Galatians", "Ephesians", "Philippians", "Colossians", "1 Thessalonians", "2 Thessalonians",
    "1 Timothy", "2 Timothy", "Titus", "Philemon", "Hebrews", "James", "1 Peter", "2 Peter",
    "1 John", "2 John", "3 John", "Jude", "Revelation"
};
// Old Testament and New Testament ==============================================================================
const set<string> OT_BOOKS = {
    "Genesis", "Exodus", "Leviticus", "Numbers", "Deuteronomy",
    "Joshua", "Judges", "Ruth", "1 Samuel", "2 Samuel",
    "1 Kings", "2 Kings", "1 Chronicles", "2 Chronicles",
    "Ezra", "Nehemiah", "Tobit", "Judith", "Esther", "1 Maccabees", "2 Maccabees",
    "Job", "Psalms", "Proverbs", "Ecclesiastes", "Song of Songs", "Wisdom", "Sirach",
    "Isaiah", "Jeremiah", "Lamentations", "Baruch", "Ezekiel", "Daniel", "Hosea",
    "Joel", "Amos", "Obadiah", "Jonah", "Micah", "Nahum", "Habakkuk", "Zephaniah",
    "Haggai", "Zechariah","Malachi"
};
const set<string> NT_BOOKS = {
    "Matthew", "Mark", "Luke", "John", "Acts", "Romans", "1 Corinthians", "2 Corinthians",
    "Galatians", "Ephesians", "Philippians", "Colossians", "1 Thessalonians", "2 Thessalonians",
    "1 Timothy", "2 Timothy", "Titus", "Philemon", "Hebrews", "James", "1 Peter", "2 Peter",
    "1 John", "2 John", "3 John", "Jude", "Revelation"
};

// ==============================================================================================================


const set<string> PENTATEUCH_BOOK = {
    "Genesis", "Exodus", "Leviticus", "Numbers", "Deuteronomy"
};
const set<string> HISTORICAL_BOOK = {
    "Joshua", "Judges", "Ruth", "1 Samuel", "2 Samuel",
    "1 Kings", "2 Kings", "1 Chronicles", "2 Chronicles",
    "Ezra", "Nehemiah"
};
const set<string> BIBLICAL_NOVELLA_BOOK = {
    "Tobit", "Judith", "Esther", "1 Maccabees", "2 Maccabees"
};
const set<string> WISDOM_BOOK = {
    "Job", "Psalms", "Proverbs", "Ecclesiastes", "Song of Songs", "Wisdom", "Sirach"
};
const set<string> PROPHET_BOOK = {
    "Isaiah", "Jeremiah", "Lamentations", "Baruch", "Ezekiel", "Daniel", "Hosea",
    "Joel", "Amos", "Obadiah", "Jonah", "Micah", "Nahum", "Habakkuk", "Zephaniah",
    "Haggai", "Zechariah","Malachi"
};
const set<string> GOSPEL_BOOK = {
    "Matthew", "Mark", "Luke", "John", "Acts"
};
const set<string> PAULINE_LETTER_BOOK = {
    "Romans", "1 Corinthians", "2 Corinthians",
    "Galatians", "Ephesians", "Philippians", "Colossians", "1 Thessalonians", "2 Thessalonians",
    "1 Timothy", "2 Timothy", "Titus", "Philemon", "Hebrews"
};
const set<string> CATHOLIC_LETTER_BOOK = {
    "James", "1 Peter", "2 Peter",
    "1 John", "2 John", "3 John", "Jude", "Revelation"
};


constexpr unsigned short int BOOK_COUNT = std::size(BOOKS);

class Book final : public BibleTreeNode {
    string _name;
    unsigned short int _type; // You can ignore this if you want
    unsigned short int _section; // You can ignore this if you want ... but it would be fun to play with!
    unsigned short int _orderNumber;

public:
    Book(const string& name, unsigned short int orderNumber);
    const string& GetName() const;
    string GetType() const;
    string GetSection() const;
    virtual string ToString() const override;

    void AddChapter(Chapter* chapter);
    static short int GetBookType(const string& bookName);
    static short int GetBookSection(const string& bookName);
};



#endif //BOOK_H
