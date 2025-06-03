#include "chapter.h"

using std::to_string;

/**
 * Constructor for the chapter class
 * Initializes the chapter with it's number
 *
 * @param number the chapter number
 */
Chapter::Chapter(unsigned short int number) : _number(number){  // initializes and sets _number
}


/**
 * Returns a string representation of the chapter
 *
 * @return a formatted string describing the chapter
 */
string Chapter::ToString() const {
    return "Chapter " + to_string(_number);
}


/**
 * Retrives the chapter number
 *
 * @return unsigned short int representing the chapter number
 */
unsigned short int Chapter::GetNumber() const {
    return _number;
}


/**
 * Adds a verse as a child node to the chapter
 * Ensures that the input pointer is valid before adding
 *
 * @param verse a pointer to a verse object that belongs to the chapter
 */
void Chapter::AddVerse(Verse* verse) {
    if (verse != nullptr) {
      AddChild(verse);
    }
}

