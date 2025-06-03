#include "verse.h"

using std::to_string;

/**
 * Constructor for the Verse class
 * Initializes a verse object with the given verse text and number
 * @param text the text of the verse
 * @param number the verse number
 */
Verse::Verse(const string& text, unsigned short int number) : _text(text), _number(number) {    // Initializes teh verse and sets the _text and _number
}

/**
 * Returns the verse's text content
 *
 * @return a string containing the verse's text
 */
string Verse::GetText() const {
    return _text;
}


/**
 * Returns the verse number
 *
 * @return unsigned short int representing the verse number
 */
unsigned short int Verse::GetNumber() const {
    return _number;
}


/**
 * Provides a formatted string representation of the verse
 *
 * @return a string with the verse number and text, properly formatted
 */
string Verse::ToString() const {
    return "(" + to_string(GetNumber()) + ") " + GetText();
}