#include "chapter.h"
#include <string>

using std::to_string;

Chapter::Chapter(unsigned short int number) : _number(number){
}


string Chapter::ToString() const {
    return "Chapter " + to_string(_number);
}


unsigned short int Chapter::GetNumber() const {
    return _number;
}

void Chapter::AddVerse(Verse* verse) {
    if (verse != nullptr) {
      AddChild(verse);
    }
}

