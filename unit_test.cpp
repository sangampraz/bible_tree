#include "bible_tree_node.h"
#include "verse.h"
#include "chapter.h"
#include "book.h"
#include "bible.h"

#include <iostream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <fstream>

using std::cout;
using std::endl;
using std::fixed;
using std::setw;
using std::left;
using std::ostream;
using std::stringstream;
using std::vector;

void Test(bool condition, const char* message);
ostream& Traverse(ostream&, BibleTreeNode* node, unsigned int level = 0);

int main(int argc, char *argv[]) {
    // Test classes separately

    // =======================================================================================
    //          BibleTreeNode Tests
    BibleTreeNode* bibleTreeNode = new BibleTreeNode();
    Test(bibleTreeNode->ToString() == "", "Emtpy Name");
    Test(bibleTreeNode->GetParent() == nullptr, "Emtpy Parent");
    Test(bibleTreeNode->GetChildCount() == 0, "Emtpy ChildCount");
    Test(bibleTreeNode->GetChild(0) == nullptr, "Nothing in position 0");
    Test(bibleTreeNode->IsRoot() == true, "Node should be root");
    bibleTreeNode->SetParent(bibleTreeNode);
    Test(bibleTreeNode->IsRoot() == false, "After setting parent, should not be root");
    bibleTreeNode->AddChild(new BibleTreeNode());
    Test(bibleTreeNode->GetChildCount() == 1, "One Child");
    Test(bibleTreeNode->GetChild(0) != nullptr, "Something in position 0");
    Test(bibleTreeNode->GetChild(0)->ToString() == "", "Child with emtpy name");
    Test(bibleTreeNode->GetChild(0)->GetParent() == bibleTreeNode, "Child parent should be the parent");
    delete bibleTreeNode;
    bibleTreeNode = nullptr;
    // =======================================================================================


    // =======================================================================================
    //          Book Tests
    bibleTreeNode = new Book("Matthew", 30);
    Book* book = dynamic_cast<Book*>(bibleTreeNode);
    Test(book != nullptr, "Dynamic Cast should be successful");
    Test(book->GetParent() == nullptr, "Parent should be nullptr");
    Test(book->GetName() == "Matthew", "Checking GetName");
    Test(book->ToString() == "Book: Matthew", "Checking ToString");
    Test(book->GetChildCount() == 0, "Checking GetChildCount: No Chapters");
    book->AddChapter(new Chapter(9009));
    book->AddChapter(new Chapter(8001));
    Test(book->GetChildCount() == 2, "Checking GetChildCount: 2 Chapters");
    Test(book->GetChild(0)->ToString() == "Chapter 9009", "Getting Chapter[0]");
    Test(book->GetChild(1)->ToString() == "Chapter 8001", "Getting Chapter[1]");
    Test(book->GetChild(0)->GetParent() == book, "Chapter[0] parent should be the book");
    Test(book->GetChild(1)->GetParent() == book, "Chapter[1] parent should be the book");

    delete bibleTreeNode;
    bibleTreeNode = nullptr;
    // =======================================================================================


    // =======================================================================================
    //          Chapter Tests
    bibleTreeNode = new Chapter(500);
    Chapter* chapter = dynamic_cast<Chapter*>(bibleTreeNode);
    Test(chapter != nullptr, "Dynamic Cast should be successful");
    Test(chapter->GetParent() == nullptr, "Parent should be the parent");
    Test(chapter->ToString() == "Chapter 500", "Checking ToString");
    Test(chapter->GetNumber() == 500, "Checking Number");
    chapter->AddVerse(new Verse("Alpha", 1));
    chapter->AddVerse(new Verse("Gamma", 2));
    Test(chapter->GetChildCount() == 2, "Checking GetChildCount: 2 Verses");
    Test(chapter->GetChild(0)->ToString() == "(1) Alpha", "Getting Verse[0]");
    Test(chapter->GetChild(1)->ToString() == "(2) Gamma", "Getting Verse[1]");
    Test(chapter->GetChild(0)->GetParent() == chapter, "Verse[0] parent should be the book");
    Test(chapter->GetChild(1)->GetParent() == chapter, "Verse[1] parent should be the book");
    delete bibleTreeNode;
    bibleTreeNode = nullptr;

    // =======================================================================================


    // =======================================================================================
    //          Verse Tests
    // =======================================================================================
    bibleTreeNode = new Verse("Amigo", 42);
    Verse* verse = dynamic_cast<Verse*>(bibleTreeNode);
    Test(verse != nullptr, "Dynamic Cast should be successful");
    Test(verse->GetParent() == nullptr, "Parent should be nullptr");
    Test(verse->GetChildCount() == 0, "Checking GetChildCount: No children");
    Test(verse->GetText() == "Amigo", "Checking GetText");
    Test(verse->GetNumber() == 42, "Checking GetNumber");
    Test(verse->ToString() == "(42) Amigo", "Checking ToString");
    delete bibleTreeNode;
    bibleTreeNode = nullptr;


    // =======================================================================================
    //          Hard Coded Tree Tests
    //
    /* Tree to build:
                          root
                        /       \
                       /         \________________|
                     Alpha                       Beta
                    /      \                       |
                   /        \                      |
                  /          \                     |
                 /            \                    |
                /              \                   |
               /                \                  |
              CH1               CH2               CH1
               |             /.  |.  \             |
               |            /.   |.   \            |
               |           /.    |.    \           |
               |.         /.     |.     \.         |
               |          |      |       |         |
             1:A1-1    1:A2-1  2:A2-2  3:A2-3    1:B1-1

    The expected output from the given traversal is:

    Book: Alpha
        Chapter 1
            (1) A1-1
        Chapter 2
            (1) A2-1
            (2) A2-2
            (3) A2-3
    Book: Beta
        Chapter 1
            (1) B1-1
    */
    const string TRAVERSE_OUTPUT =
        "\n"
        "\tBook: Alpha\n"
        "\t\tChapter 1\n"
        "\t\t\t(1) A1-1\n"
        "\t\tChapter 2\n"
        "\t\t\t(1) A2-1\n"
        "\t\t\t(2) A2-2\n"
        "\t\t\t(3) A2-3\n"
        "\tBook: Beta\n"
        "\t\tChapter 1\n"
        "\t\t\t(1) B1-1\n";

    stringstream out;
    BibleTreeNode* root = new BibleTreeNode();
    root->AddChild(new Book("Alpha", 0));
    root->AddChild(new Book("Beta", 1));

    root->GetChild(0)->AddChild(new Chapter(1));
    root->GetChild(0)->AddChild(new Chapter(2));
    root->GetChild(1)->AddChild(new Chapter(1));

    root->GetChild(0)->GetChild(0)->AddChild(new Verse("A1-1", 1));
    root->GetChild(0)->GetChild(1)->AddChild(new Verse("A2-1", 1));
    root->GetChild(0)->GetChild(1)->AddChild(new Verse("A2-2", 2));
    root->GetChild(0)->GetChild(1)->AddChild(new Verse("A2-3", 3));
    root->GetChild(1)->GetChild(0)->AddChild(new Verse("B1-1", 1));
    Traverse(out, root);
    Test(out.str() == TRAVERSE_OUTPUT,"Traversal output matched");
    delete root;
    root = nullptr;

    // =======================================================================================


    // =======================================================================================
    //          Bible Tests
    stringstream input(
            "# This file will be used for the first phase of unit tests\n"
            "# I wrote this file thinking about dinner\n"
            "\n"
            "Volume I 1:1\tCoding is fun.\n"
            "Volume I 1:2\tMuch, much fun.\n"
            "Volume I 1:3\tIs it possible to come to existence without essence ?\n"
            "Volume I 1:4\tA rock exists, but until someone decides what it is it doesn't have an essence.\n"
            "Volume I 2:1\tI used to regularly dream that I was able to fly.\n"
            "Volume I 2:2\tTom Petty used to sing {Learning to Fly.}\n"
            "Volume I 2:3\tJoe Satriani plays {Flying in a blue dream.}\n"
            "Volume I 2:4\tEverything that is and will ever be has been conceived before anything was at all.\n"
            "Volume I 2:5\tWhat is existence?\n"
            "# Some of the statements here are random lines\n"
            "# Some other statements I took from some courses I am currently taking\n"
            "# So... maybe some of these will not make sense... because it doesn't make sense!\n"
            "Volume II 1:1\tThe world goes round and round.\n"
            "Volume II 1:2\tIt will eventually fall to the sun under its gravitational field.\n"
            "\n"
            "Volume II 1:3\tBut before that happens, it is more likely that the sun will expand and burn the planet.\n"
            "Volume II 1:4\tHowever, we can decide that the sun will not expand, since we can decide its essence.\n"
            "Volume II 1:5\tIn any case, it will happen in a future very far away.\n"
            "Volume II 2:1\tNobody has seen an electron, therefore it doesn't exist.\n"
            "Volume III 1:1\tI wonder if we are ever going to be able to go to another human-inhabitable planet.\n"
    );
    stringstream EXPECTED_OUTPUT (
    "Bible (The Test)\n"
    "\n"
    "\tBook: Volume I\n"
    "\t\tChapter 1\n"
    "\t\t\t(1) Coding is fun.\n"
    "\t\t\t(2) Much, much fun.\n"
    "\t\t\t(3) Is it possible to come to existence without essence ?\n"
    "\t\t\t(4) A rock exists, but until someone decides what it is it doesn't have an essence.\n"
    "\t\tChapter 2\n"
    "\t\t\t(1) I used to regularly dream that I was able to fly.\n"
    "\t\t\t(2) Tom Petty used to sing {Learning to Fly.}\n"
    "\t\t\t(3) Joe Satriani plays {Flying in a blue dream.}\n"
    "\t\t\t(4) Everything that is and will ever be has been conceived before anything was at all.\n"
    "\t\t\t(5) What is existence?\n"
    "\tBook: Volume II\n"
    "\t\tChapter 1\n"
    "\t\t\t(1) The world goes round and round.\n"
    "\t\t\t(2) It will eventually fall to the sun under its gravitational field.\n"
    "\t\t\t(3) But before that happens, it is more likely that the sun will expand and burn the planet.\n"
    "\t\t\t(4) However, we can decide that the sun will not expand, since we can decide its essence.\n"
    "\t\t\t(5) In any case, it will happen in a future very far away.\n"
    "\t\tChapter 2\n"
    "\t\t\t(1) Nobody has seen an electron, therefore it doesn't exist.\n"
    "\tBook: Volume III\n"
    "\t\tChapter 1\n"
    "\t\t\t(1) I wonder if we are ever going to be able to go to another human-inhabitable planet.\n"
            // "Bible (The Test)\n"
        // "\n"
        // "\tBook: Volume I\n"
        // "\t\tChapter 1\n"
        // "\t\t\t(1) Volume I 1:1    Coding is fun.\n"
        // "\t\t\t(2) Volume I 1:2    Much, much fun.\n"
        // "\t\t\t(3) Volume I 1:3    Is it possible to come to existence without essence ?\n"
        // "\t\t\t(4) Volume I 1:4    A rock exists, but until someone decides what it is it doesn't have an essence.\n"
        // "\t\tChapter 2\n"
        // "\t\t\t(1) Volume I 2:1    I used to regularly dream that I was able to fly.\n"
        // "\t\t\t(2) Volume I 2:2    Tom Petty used to sing {Learning to Fly.}\n"
        // "\t\t\t(3) Volume I 2:3    Joe Satriani plays {Flying in a blue dream.}\n"
        // "\t\t\t(4) Volume I 2:4    Everything that is and will ever be has been conceived before anything was at all.\n"
        // "\t\t\t(5) Volume I 2:5    What is existence?\n"
        // "\tBook: Volume II\n"
        // "\t\tChapter 1\n"
        // "\t\t\t(1) Volume II 1:1   The world goes round and round.\n"
        // "\t\t\t(2) Volume II 1:2   It will eventually fall to the sun under its gravitational field.\n"
        // "\t\t\t(3) Volume II 1:3   But before that happens, it is more likely that the sun will expand and burn the planet.\n"
        // "\t\t\t(4) Volume II 1:4   However, we can decide that the sun will not expand, since we can decide its essence.\n"
        // "\t\t\t(5) Volume II 1:5   In any case, it will happen in a future very far away.\n"
        // "\t\tChapter 2\n"
        // "\t\t\t(1) Volume II 2:1   Nobody has seen an electron, therefore it doesn't exist.\n"
        // "\tBook: Volume III\n"
        // "\t\tChapter 1\n"
        // "\t\t\t(1) Volume III 1:1  I wonder if we are ever going to be able to go to another human-inhabitable planet.\n"
        ); // 26 lines in the expected output!
    stringstream traversalOutput;
    Bible* bible = new Bible(input, "The Test");
    bible->PreOrderTraversal(traversalOutput);
    cout << string(80, '-') << endl;
    bible->PreOrderTraversal(cout);
    cout << string(80, '-') << endl;
    // Checking the traversal tree line by line
    string expected, actual;
    auto traversalCount = 0;
    while (getline(EXPECTED_OUTPUT, expected) && getline(traversalOutput, actual)) {
        //Test(expected == actual, (string("Traversal string matched: ") + (expected.empty() ? "" : expected.substr(0, 3))).c_str());
        Test(expected == actual, (string("Traversal string matched: ") + std::to_string(traversalCount + 1)).c_str());
        if (expected == actual) {
            traversalCount++;
        }
    }
    cout << "- - - - Traversal Lines Passed: (" << left << setw(5) << traversalCount << ") - - - -" << endl;

    // Test Queries
    vector<Verse*> verses;

    const string QUERY_ONE[] = {
        "(2) Tom Petty used to sing {Learning to Fly.}",
        "(3) Joe Satriani plays {Flying in a blue dream.}",
        "(4) Everything that is and will ever be has been conceived before anything was at all."
    };

    verses = bible->Query("Volume I 2:2-4");

    if (verses.size() == 3) {
        auto verseNumber = 0;
        for (auto aVerse : verses) {
            Test(aVerse->ToString() == QUERY_ONE[verseNumber], (string("Verse Matched: ") + std::to_string(verseNumber + 1)).c_str());
            verseNumber++;
            //cout << verse->ToString() << endl;
        }
    }else{
        Test(false, "Query 1 verse count incorrect");
    }
    const string QUERY_TWO = "(1) I wonder if we are ever going to be able to go to another human-inhabitable planet.";
    verses = bible->Query("Volume III 1:1");
    if (verses.size() == 1) {
        Test(verses[0]->ToString() == QUERY_TWO, "Verse Matched, single verse query");
        //cout << verses[0]->ToString() << endl;
    }
    verses = bible->Query("Volume III 1;2");
    Test(verses.empty(), "Malformed query, empty return");
    verses = bible->Query("Volume 1:2");
    Test(verses.empty(), "Non-existing quote, empty return");


    // Test HTML... complicated to put this here, many potential approaches to generate the HTML!
    // This needs to be graded manually!
    // The student can check out the student.html file to see what is expected for this!
    std::ofstream outfile("student.html");
    bible->CreateHTML(outfile);

#ifdef EXTRA_CREDIT
    const string QUERY_THREE[] = {
        "(3) Volume I 1:3    Is it possible to come to existence without essence ?",
        "(4) Volume I 1:4    A rock exists, but until someone decides what it is it doesn't have an essence.",
        "(1) Volume I 2:1    I used to regularly dream that I was able to fly.",
        "(2) Volume I 2:2    Tom Petty used to sing {Learning to Fly.}",
    };

    verses = bible->Query("Volume I 1:3-2:2");
    if (verses.size() == 4) {
        auto verseNumber = 0;
        for (auto aVerse : verses) {
            Test(aVerse->ToString() == QUERY_THREE[verseNumber], (string("Verse Matched: ") + std::to_string(verseNumber + 1)).c_str());
            verseNumber++;
            //cout << verse->ToString() << endl;
        }

    }else {
        Test(false, "Query X verse count incorrect");
    }

#endif


    delete bible;
    return 0;
}

void Test(const bool condition, const char* message){
    static auto passedTests = 0;
    if (condition){
        cout << "TEST PASSED (" << left << setw(50) << message << ") Total Passed: " << ++passedTests << endl;
    }else{
        cout << "TEST FAILED (" << left << setw(50) << message << ") **************" << endl;
    }
}

ostream& Traverse(ostream& output, BibleTreeNode* node, unsigned int level) {
    if (node == nullptr) {
        return output;
    }
    output  << string(level, '\t') << node->ToString() << endl;
    for (unsigned int i = 0; i < node->GetChildCount(); i++) {
        Traverse(output, node->GetChild(i), level + 1);
    }
    return output;
}