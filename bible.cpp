#include "bible.h"
#include "book.h"
#include "chapter.h"
#include "verse.h"

#include <string>
#include <sstream>
#include <stack>
#include <cctype>
#include <iomanip>

// using std::istringstream;
// using std::istream;
// using std::ostream;
// using std::string;
// using std::vector;
// using std::stack;
// using std::stringstream;
using namespace std;


Bible::Bible(istream& input, const string& translation) {
    _root = new BibleTreeNode();
    _bibleTranslation = translation;

    string line;
    Book* currentBook = nullptr;
    Chapter* currentChapter = nullptr;
    string currentBookName = "";
    unsigned int currentChapterNumber = 0;

    while (getline(input, line)) {
        if (line.empty() || line[0] == '#') continue;

        istringstream iss(line);
        string bookName;
        string chapterAndVerse;
        string word;

        while (iss >> word) {
            if (isdigit(word[0])) break;
            if (!bookName.empty()) bookName += " ";
            bookName += word;
        }

        chapterAndVerse = word;

        string verseText;
        getline(iss, verseText);
        verseText.erase(0, verseText.find_first_not_of(" \t"));
        verseText.erase(verseText.find_last_not_of(" \t") + 1);

        size_t colon = chapterAndVerse.find(':');
        if (colon == string::npos) continue;

        unsigned int chapterNumber = 0;
        unsigned int verseNumber = 0;

        try {
            chapterNumber = std::stoi(chapterAndVerse.substr(0, colon));
            verseNumber = std::stoi(chapterAndVerse.substr(colon + 1));
        } catch (...) {
            continue;
        }

        if (bookName != currentBookName) {
            currentBookName = bookName;
            currentChapterNumber = 0;
            currentBook = new Book(bookName, _root->GetChildCount());
            _root->AddChild(currentBook);
        }

        if (chapterNumber != currentChapterNumber) {
            currentChapterNumber = chapterNumber;
            currentChapter = new Chapter(chapterNumber);
            currentBook->AddChapter(currentChapter);
        }

        Verse* verse = new Verse(verseText, verseNumber);
        currentChapter->AddVerse(verse);
    }
}



Bible::~Bible() {
    delete _root;
    _root = nullptr;
}



void Bible::PreOrderTraversal(ostream& output) const {
    if (!_root) return;

    output << "Bible (" << _bibleTranslation << ")" << std::endl << std::endl;

    stack<std::pair<BibleTreeNode*, int>> stack;
    for (int i = _root->GetChildCount() - 1; i >= 0; i--) {
        stack.push({_root->GetChild(i), 1});
    }

    while (!stack.empty()) {
        auto [current, level] = stack.top();
        stack.pop();

        output << string(level, '\t') << current->ToString() << std::endl;

        for (int i = current->GetChildCount() - 1; i >= 0; --i) {
            stack.push({current->GetChild(i), level + 1});
        }
    }
}

// void Bible::PreOrderTraversal(ostream &output) const {
//     if (_root == nullptr) {
//         return;
//     }
//     output << "Bible (" << _bibleTranslation << ")" << endl << endl;
//     if (_root->GetParent() == nullptr) {
//         BibleTreeNode* tmp = _root;
//     }
//     //
//     for (unsigned int i = 0; i < _root->GetChildCount(); i++) {
//         _root = _root->GetChild(i);
//         PreOrderTraversal(output);
//     }
// }




vector<Verse*> Bible::Query(const string& query) const {
    vector<Verse*> result;
    string bookName;
    unsigned int chapterNum = 0, verseStart = 0, verseEnd = 0;

    size_t colonPos = query.find(':');
    if (colonPos == string::npos) return result;

    size_t spacePos = query.rfind(' ', colonPos);
    if (spacePos == string::npos) return result;

    bookName = query.substr(0, spacePos);
    string chapterStr = query.substr(spacePos + 1, colonPos - spacePos - 1);
    string verseStr = query.substr(colonPos + 1);

    try {
        chapterNum = std::stoi(chapterStr);

        size_t dashPos = verseStr.find('-');
        if (dashPos == string::npos) {
            verseStart = verseEnd = std::stoi(verseStr);
        } else {
            verseStart = std::stoi(verseStr.substr(0, dashPos));
            verseEnd = std::stoi(verseStr.substr(dashPos + 1));
        }
    } catch (...) {
        return result;
    }

    for (unsigned int i = 0; i < _root->GetChildCount(); ++i) {
        Book* book = dynamic_cast<Book*>(_root->GetChild(i));
        if (book && book->GetName() == bookName) {
            for (unsigned int j = 0; j < book->GetChildCount(); ++j) {
                Chapter* chapter = dynamic_cast<Chapter*>(book->GetChild(j));
                if (chapter && chapter->GetNumber() == chapterNum) {
                    for (unsigned int k = 0; k < chapter->GetChildCount(); ++k) {
                        Verse* verse = dynamic_cast<Verse*>(chapter->GetChild(k));
                        if (verse) {
                            unsigned int num = verse->GetNumber();
                            if (num >= verseStart && num <= verseEnd) {
                                result.push_back(verse);
                            }
                        }
                    }
                }
            }
        }
    }

    return result;
}




ostream& Bible::CreateHTML(ostream& output) const {
    output << "<!DOCTYPE html>\n";
    output << "<html lang=\"en\">\n";
    output << "\t<head>\n";
    output << "\t\t<title>The Bible</title>\n";
    output << "\t\t<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">\n";
    output << "\t\t<meta charset=\"UTF-8\">\n";
    output << "\t\t<link rel=\"stylesheet\" href=\"bible.css\">\n";
    output << "\t</head>\n";
    output << "<body>\n";

    output << "\t<details>\n";
    output << "\t\t<summary>The Bible: " << _bibleTranslation << "</summary>\n";
    output << "\t\t<div>\n";

    for (unsigned int i = 0; i < _root->GetChildCount(); ++i) {
        Book* book = dynamic_cast<Book*>(_root->GetChild(i));
        if (book) {
            output << "\t\t\t<details>\n";
            output << "\t\t\t\t<summary>" << book->GetName() << "</summary>\n";
            output << "\t\t\t\t<div>\n";

            for (unsigned int j = 0; j < book->GetChildCount(); ++j) {
                Chapter* chapter = dynamic_cast<Chapter*>(book->GetChild(j));
                if (chapter) {
                    output << "\t\t\t\t\t<details>\n";
                    output << "\t\t\t\t\t\t<summary>Chapter " << chapter->GetNumber() << "</summary>\n";
                    output << "\t\t\t\t\t\t<div>\n";
                    output << "\t\t\t\t\t\t\t<p class=\"verse\">\n";

                    for (unsigned int k = 0; k < chapter->GetChildCount(); ++k) {
                        Verse* verse = dynamic_cast<Verse*>(chapter->GetChild(k));
                        if (verse) {
                            output << "\t\t\t\t\t\t\t\t<sup>" << verse->GetNumber() << "</sup>" << verse->GetText() << "\n";
                        }
                    }

                    output << "\t\t\t\t\t\t\t</p>\n";
                    output << "\t\t\t\t\t\t</div>\n";
                    output << "\t\t\t\t\t</details>\n";
                }
            }

            output << "\t\t\t\t</div>\n";
            output << "\t\t\t</details>\n";
        }
    }

    output << "\t\t</div>\n";
    output << "\t</details>\n";
    output << "</body>\n";
    output << "</html>\n";

    return output;
}
