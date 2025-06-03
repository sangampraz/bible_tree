#include "book.h"


/**
 * Constructor for the book class
 * Initializes a book node with it's name and order number in the bible
 * By default, _type and _section are set to 0
 *
 * @param name
 * @param orderNumber
 */
Book::Book(const string& name, unsigned short int orderNumber) : _name(name), _orderNumber(orderNumber) {   // initializes and sets _name and _orderNumber
    _type = 0;
    _section = 0;
}


/**
 * Returns the name of the book
 *
 * @return a reference to the string name of the book
 */
const string& Book::GetName() const {
    return _name;
}


/**
 * Returns a readable string representation of type of the book
 *
 * @return a string from the TYPES array using the _type index
 */
string Book::GetType() const {
    return TYPES[_type];
}


/**
 * Returns the section name of the book
 *
 * @return a string from the SECTION array using the _section index
 */
string Book::GetSection() const {
    return SECTIONS[_section];
}


/**
 * Returns a formatted string representation of the book
 *
 * @return a string describing the book
 */
string Book::ToString() const {
    return "Book: " + _name;
}


/**
 * Adds a chapter to the book
 * each chapter is a child of a book in the bible tree
 *
 * @param chapter a pointer to a chapter object to add to the book
 */
void Book::AddChapter(Chapter* chapter) {
    if (chapter != nullptr) {
        AddChild(chapter);
    }
}


/**
 * Placeholder for determining the Testament type of a book
 * Can be implemented to return a constant from TYPES[] based on book name.
 *
 * @param bookName the name of the book being traversed
 * @return an integer representing the Testament type, or -1 if unknown
 */
short int Book::GetBookType(const string& bookName) { // can update this
    return -1;
}


/**
 * Placeholder for determining the section of a book
 * Can be implemented to return a constant from SECTION[] based on book name
 *
 * @param bookName the name of the book being traversed
 * @return an integer representing the book section, or -1 if unknown
 */
short int Book::GetBookSection(const string& bookName) { // can update this
    return -1;
}

