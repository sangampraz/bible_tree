#include "verse.h"
#include <string>

using std::to_string;

Verse::Verse(const string& text, unsigned short int number) : _text(text), _number(number) {
}


string Verse::GetText() const {
    return _text;
}


unsigned short int Verse::GetNumber() const {
    return _number;
}


string Verse::ToString() const {
    return "(" + to_string(GetNumber()) + ") " + GetText();
}