#include "book.h"
#include <string>


Book::Book(const string& name, unsigned short int orderNumber) : _name(name), _orderNumber(orderNumber) {
    _type = 0;
    _section = 0; // can update this
}


const string& Book::GetName() const {
    return _name;
}


string Book::GetType() const {
    return TYPES[_type];
}


string Book::GetSection() const {
    return SECTIONS[_section];
}


string Book::ToString() const {
    return "Book: " + _name;
}


void Book::AddChapter(Chapter* chapter) {
    if (chapter != nullptr) {
        AddChild(chapter);    //need to fix this
    }
}


short int Book::GetBookType(const string& bookName) { // can update this
    return -1;
}

short int Book::GetBookSection(const string& bookName) { // can update this
    return -1;
}

