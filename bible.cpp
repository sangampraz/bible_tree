#include "bible.h"
#include "book.h"

#include <sstream>

using namespace std;
static void PreOrderTraversalHelper(BibleTreeNode* node, int level, ostream& output);   // helper function declaration


/**
 * Constructor
 * Constructs the bible tree from an input stream
 * Initializes the root node and parses the input line-by-line to build the hierarchical structure
 *
 * @param input input stream
 * @param translation name of the bible translation
 */
Bible::Bible(istream& input, const string& translation) {
    _root = new BibleTreeNode();                                                        // initialize the root fo the tree
    _bibleTranslation = translation;                                                    // save the translation

    string line;
    Book* currentBook = nullptr;
    Chapter* currentChapter = nullptr;
    string currentBookName = "";
    unsigned int currentChapterNumber = 0;

    while (getline(input, line)) {                                                // read teh file line-by-line
    if (!line.empty() && line[0] != '#') {
        istringstream iss(line);
        string bookName;
        string chapterAndVerse;
        string word;

        while (iss >> word) {                                                            // Extract book name and chapter:verse token
            if (word.find(':') != string::npos) {
                chapterAndVerse = word;
                break;
            }
            if (!bookName.empty()) bookName += " ";
            bookName += word;
        }

        if (!chapterAndVerse.empty()) {
            string verseText;
            getline(iss, verseText);                                              // remainder is the verse text
            verseText.erase(0, verseText.find_first_not_of(" \t"));             // trim leading spaces

            size_t colon = chapterAndVerse.find(':');                                 // splits into chapter and verse
            if (colon < chapterAndVerse.size()) {
                string chapterStr = chapterAndVerse.substr(0, colon);
                string verseStr = chapterAndVerse.substr(colon + 1);

                bool validChapter = true;                                               // Check if chapterStr is all digits
                for (unsigned int i = 0; i < chapterStr.length(); i++) {
                    if (!isdigit(chapterStr[i])) {
                        validChapter = false;
                        break;
                    }
                }

                bool validVerse = true;                                                 // Check if verseStr is all digits
                for (unsigned int i = 0; i < verseStr.length(); i++) {
                    if (!isdigit(verseStr[i])) {
                        validVerse = false;
                        break;
                    }
                }

                if (validChapter && validVerse) {
                    unsigned int chapterNumber = stoi(chapterStr);
                    unsigned int verseNumber = stoi(verseStr);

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

                    Verse* verse = new Verse(verseText, verseNumber);                       // create and add new verse node
                    currentChapter->AddVerse(verse);
                }
            }
        }
    }
    }

}


/**
 * Destructor for the bible class
 * Deletes the root node, which recursively deletes the entire tree
 */
Bible::~Bible() {
    delete _root;
    _root = nullptr;
}


/**
 * PreOrderTraversal
 * Performs a pre-order travrsal of the bible tree and prints the structure to the provided output stream
 *
 * @param output output stream
 */
void Bible::PreOrderTraversal(ostream& output) const {
    if (!_root) return;

    output << "Bible (" << _bibleTranslation << ")" << std::endl << std::endl;

    for (unsigned int i = 0; i < _root->GetChildCount(); ++i) {                             // start recursion for each child of the root
        PreOrderTraversalHelper(_root->GetChild(i), 1, output);
    }
}


/**
 * PreOrderTraversalHelper
 * Recursive helper function to print each node with tabbed indentation
 *
 * @param node pointer to the current node
 * @param level current tree depth
 * @param output output stream for traversal result
 */
static void PreOrderTraversalHelper(BibleTreeNode* node, int level, ostream& output) {
    if (!node) return;

    output << string(level, '\t') << node->ToString() << std::endl;

    for (unsigned int i = 0; i < node->GetChildCount(); ++i) {
        PreOrderTraversalHelper(node->GetChild(i), level + 1, output);
    }
}


/**
 * Query
 * Finds and return a vector of verses pointers matching a bible query
 *
 * @param query bible reference in string format
 * @return a vector of matching verse pointers
 */
vector<Verse*> Bible::Query(const string& query) const {
    vector<Verse*> result;
    string bookName;
    unsigned int chapterNum = 0, verseStart = 0, verseEnd = 0;

    size_t colonPos = query.find(':');                                                      //Loctate key delimiters0
    if (colonPos == string::npos)
        return result;

    size_t spacePos = query.rfind(' ', colonPos);
    if (spacePos == string::npos)
        return result;

    bookName = query.substr(0, spacePos);                                               // extract book name and numbers
    string chapterStr = query.substr(spacePos + 1, colonPos - spacePos - 1);
    string verseStr = query.substr(colonPos + 1);

    for (size_t i = 0; i < chapterStr.length(); i++) {                                       // validate chapter
        if (!isdigit(chapterStr[i]))
            return result;
    }

    for (size_t i = 0; i < verseStr.length(); i++) {                                        // validate verse
        if (!isdigit(verseStr[i]) && verseStr[i] != '-')
            return result;
    }

    chapterNum = stoi(chapterStr);

    size_t dashPos = verseStr.find('-');
    if (dashPos == string::npos) {
        verseStart = verseEnd = stoi(verseStr);
    } else {
        string startStr = verseStr.substr(0, dashPos);
        string endStr = verseStr.substr(dashPos + 1);

        for (size_t i = 0; i < startStr.length(); i++) {
            if (!isdigit(startStr[i]))
                return result;
        }
        for (size_t i = 0; i < endStr.length(); i++) {
            if (!isdigit(endStr[i]))
                return result;
        }

        verseStart = stoi(startStr);
        verseEnd = stoi(endStr);
    }

    // Traverse the tree and collect matching verse
    for (unsigned int i = 0; i < _root->GetChildCount(); i++) {
        Book* book = dynamic_cast<Book*>(_root->GetChild(i));
        if (book && book->GetName() == bookName) {
            for (unsigned int j = 0; j < book->GetChildCount(); j++) {
                Chapter* chapter = dynamic_cast<Chapter*>(book->GetChild(j));
                if (chapter && chapter->GetNumber() == chapterNum) {
                    for (unsigned int k = 0; k < chapter->GetChildCount(); k++) {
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


/**
 * CreateHTML
 * Generate an HTML representation of the full Bible tree structure
 *
 * @param output output stream to which HTML will be written
 * @return reference to the same output stream
 */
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

    for (unsigned int i = 0; i < _root->GetChildCount(); ++i) {                                         // Traverse chapters
        Book* book = dynamic_cast<Book*>(_root->GetChild(i));
        if (book) {
            output << "\t\t\t<details>\n";
            output << "\t\t\t\t<summary>" << book->GetName() << "</summary>\n";
            output << "\t\t\t\t<div>\n";

            for (unsigned int j = 0; j < book->GetChildCount(); ++j) {                                  // Traverse chapters
                Chapter* chapter = dynamic_cast<Chapter*>(book->GetChild(j));
                if (chapter) {
                    output << "\t\t\t\t\t<details>\n";
                    output << "\t\t\t\t\t\t<summary>Chapter " << chapter->GetNumber() << "</summary>\n";
                    output << "\t\t\t\t\t\t<div>\n";
                    output << "\t\t\t\t\t\t\t<p class=\"verse\">\n";

                    for (unsigned int k = 0; k < chapter->GetChildCount(); ++k) {                         // Traverse verses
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
