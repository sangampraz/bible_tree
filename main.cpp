#include "bible_tree_node.h"
#include "book.h"
#include "chapter.h"
#include "verse.h"
#include "bible.h"

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>

using std::cout;
using std::endl;
using std::string;
using std::stringstream;
using std::ifstream;
using std::getline;
using std::vector;
using std::ofstream;


int main(int argc, const char * argv[]) {
    if (argc != 4) {
        cout << "Usage: " << argv[0] << " <input_file> <html_file> <translation>" << endl;
        return 1;
    }
    const auto IN_FILENAME = argv[1];
    const auto HTML_FILENAME = argv[2];

    ifstream input(IN_FILENAME);
    Bible bible(input, argv[3]);
    bible.PreOrderTraversal(cout);
    ofstream out(HTML_FILENAME);
    bible.CreateHTML(out);
    return 0;
}

