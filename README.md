[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/8p6WxO2h)
# Bible Book Tree Builder

# Goal
The goal of this assignment is to create a tree to represent a bible. In this lab you will practice the following concepts:
* Building trees
* Traversing trees
* Searching on a tree
* Practice and review:
  * Dynamic memory management
  * Streams input and output
  * String manipulation

## The Bible Tree

The Christian Bible is a collection of books that contains stories (in many literary genres) about who God is and how He relates to us. The Bible is divided into two big parts: The Old Testament and the New Testament. A very simple distinction is that the Old Testament is before Jesus, and the New Testament is after Jesus. The Bible contains a significant part of what God has revealed to us, His children. As an interesting note, there are many amazing things about the Bible, but one that fascinates me is how to successfully interpret the Bible. To do that a person needs to keep it **all** in tension. Like a spring-bed. Nothing in one part of the Bible can contradict something in another. And everything needs to be read through the lens of the fullness of revelation, that is with Jesus in mind.

About the tree, there are many ways we could represent the Bible tree, as the Bible is organized in many ways. Below is one possible organization.

### Bible Organization: Full

* Bible (root)
  * Old Testament
    * Pentateuch
      * Genesis
      * Exodus
      * Leviticus
      * Numbers
      * Deuteronomy
    * Historical
      * Joshua
      * Judges
      * Ruth
      * 1 Samuel
      * 2 Samuel
      * ...
    * Novellas
      * Tobit
      * Judith
      * Esther
      * 1 Maccabees
      * 2 Maccabees
    * Wisdom
      * Job
      * Psalms
      * ...
    * Prophetic
      * Isaiah
      * Jeremiah
      * Lamentations
      * ...
  * New Testament
    * Gospels
      * Matthew
      * Mark
      * Luke
      * John
      * Acts
    * New Testament Letters
      * Romans
      * 1 Corinthians
      * ...
    * Catholic Letters
      * James
      * 1 Peter
      * 2 Peter
      * ...
      * Revelations

Structure taken from the [United States Conference of Catholic Bishops](https://bible.usccb.org/bible)

Clearly, this organization represents a tree tha has the whole Bible as the root, with two immediate children, Old Testament and New Testament. The New Testament has in turn three children, and the Gospels part has five children.

Furthermore, and not revealed on this structure, each book can be divided in having a branch to a child for each chapter, and each chapter would have its verses as its children.

Fortunately, you are not expected to model the **whole** structure!

### Bible Tree, your assignment structure

Your structure is much simpler. See below.

* Bible
  * Genesis
    * Chapter 1
      * Verse 1: xxxxxxxx
      * Verse 2: xxxxxxxx
      * Verse 3: xxxxxxxx
      * ...
    * Chapter 2
      * Verse 1: yyyyyyyy
      * Verse 2: yyyyyyyy
      * ...
    * Chapter 3
      * Verse 1: zzzzzzzz
      * Verse 2: zzzzzzzz
      * Verse 3: zzzzzzzz
      * Verse 4: zzzzzzzz
      * ...
    * ...
  * Exodus
    * Chapter 1
      * Verse 1: qqqqqqqq
      * ...
    * ...
  * ...

So, basically your tree will have a root, the root's children will be all the books from the Bible. Each book will have its chapters as children, and each chapter will have all its verses as children.

In the image below you can see a partial Bible Tree. Note that there are more books, and chapters, and verses to each of the branches.

![Bible Tree](/images/bible-tree.png)

## Your Task for this Lab

In this lab you will write code for classes that will help you represent the Bible tree. The minimum classes you are expected to create are:
1. `BibleTreeNode` this is the base class to all the classes that represent the different nodes in your tree. This is the base class for the following three classes. (Can you say what is the type of the leaves?)
2. `Book` this class derives from `BibleTreeNode` and will be used to represent a book. A difference between its base class is that the book has a name that may contain numbers and spaces. (Hint-o, Hint-o)
3. `Chapter` this class derives from `BibleTreeNode` and will be used to represent a chapter. It contains only the chapter number.
4. `Verse` this class derives from `BibleTreeNode` and will be used to represent a single verse. Objects of this class will contain the verse number and its associated text. (It would be awesome to have a list of references inside the verse to go to the parallel verses in the bible, but that's beyond this assignment)
5. `Bible` this is the controller class. The "Big Momma"! This class will be in charge to create the actual tree, it will store the root of the tree and will have the operations you are expected to implement that interact with the Bible.

## What you are given

This repository contains the following files:
* `unit_test.cpp` this file contains all the tests for your lab. **YOU CANNOT MODIFY THIS FILE**. 
* `unit-test.html` this file contains the *expected* web page generated by your code. Your program can use other techniques to show a tree-like representation of the Bible (see Academic Integrity). The idea to provide this file is for you to have a picture of what is expected. You don't have to use `details` - `summary` to achieve this results, but you are welcomed to.
* `data/` inside this directory are four files. They contain different input tests.
  * `cpdv.txt` is the Catholic Public Domain Version
  * `kjv.txt` is the King James Version
  * `mini-cpdv.txt` is a small part of the CPDV
  * `test-input` is the input used in the unit tests
* `html/` inside this folder you find examples of what is *expected* for your HTML created files. Feel free to use the CSS file or to create your own. Please, any HTML file place it here.
* `main.cpp` this file will not be used for grading. However, you are encouraged to use it for your tests as you are incrementally working on this assignment.
* The rest of the CPP ahd H files will contain the classes mentioned before. These files will have partial code, you will need to provide the definitions for anything that is declared, but you can add additional methods.

> The CPDV and KJV bibles were downloaded from [Open Bible](https://openbible.com/texts.htm).


## Class Description
This section gives a more detailed description of the classes you will need to code.

### BibleTreeNode
This is the base class to represent a node of the Bible Tree. Every node is going to be an instance of this class (or one of its derived classes).

#### Minimum Structure
| Member | Description                                                                                                                                                                 |
| ------ |-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| `_children` | A vector of pointers to `BibleTreeNode` represents all the children of a node                                                                                               |
|`_parent` | A pointer to the parent of the node. It is `nullptr` in the case of root                                                                                                    |
| Copy Constructor | Needs to be private to prevent being called. Define it empty                                                                                                                |
| Copy Assignment Operator | Needs to be private to prevent being called. Just `return *this`                                                                                                            |
| `BibleTreeNode()` | Takes care of initilializing the data members to their default values                                                                                                       |
| `~BibleTreeNode()` | This destructor needs to deallocate the dynamic memory that this node has allocated. Keep in mind that the node may have children, and they also need to deallocate memory. |
| `ToString` | Returns a `string` representation of the node. At the base class level it will only return the empty string.                                                                |
| `GetParent` | Returns the pointer to the parent node.                                                                                                                                     |
| `GetChildCount` | Returns the number of children the node has.                                                                                                                                |
| `GetChild` | Receives a number, index, and returns the child at that position. If the index is invalid it returns `nullptr`.                                                             |
| `AddChild` | Adds a child node to the node.                                                                                                                                              |
| `SetParent` | Sets the value of the `_parent` data member.                                                                                                                                |
| `IsRoot` | Returns `true` if the node is the root.                                                                                                                                     |


### Book
This class is a special kind of node. It's a second level node to represent a book. In our structure, books are always children of the root node. They have additional information: the name. They can hold more information, for instance if they belong to the New Testament or to the Old Testament, and what kind of book they are. 
#### Minimum Structure
| Member  | Description                                                                                                                                                                   |
|---------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| `_name` | This member holds the name of the book. e.g. "Genesis"                                                                                                                        |
| `_type` | This member holds the value of the Old or New Testament as expressed in the constants of the header file. (See note below)                                                    |
| `_section` | This member holds the value of the kind of book (Pentateuch or Gospel, etc.) as expressed in the constants of the header file. (See note below)                               |
| `_orderNumber` | This member holds a number to enable the sorting of the books. Books in the Bible are not sorted by name!                                                                     |
| Constructor | Initializes the name and order number of the book. Additionally and *optionally* you can use it to initialize the values of `_section` and `_type`                            |
| `GetName` | Returns the name of the book                                                                                                                                                  |
| `GetType` | Returns the string of the type. e.g. "New Testament"                                                                                                                          |
| `GetSection` | Returns the string of the section name of the book. e.g. "Prophetic"                                                                                                          |
| `ToString` | Returns a string representation of the book. The format of the string is: `Book: name`. e.g. `Book: 1 Samuel`                                                                 |
| `AddChapter` | Adds a chapter to the book. Bear in mind, adding a chapter is like adding a child to this node! Why do you think the parameter's type is `Chapter*` and not `BibleTreeNode*`? |
| `GetBookType` | This is a static method that returns the constant number associated with Old and New Testament as defined at the beginning of the header file. (See note below)               |
| `GetBookSection` | This is a static method that returns the constant number associated with the sections of the Bible as defined at the beginning of the header file. (See note below)           |

> **NOTE** The class declaration includes members that you may ignore, or use at your own discretion. `_type`, `_section` can be set to 0 if you wish, and the accessor methods can just return that value. The unit tests do not check this. Additionally, the `GetBookType` and `GetBookSection` methods can return -1 if you don't want to implement them. **In the case** you want to have fun with this, you can take advantage of the constant values, arrays, and sets declared in `book.h`.




### Chapter
This class is a special kind of node. It's a third level node to represent a chapter. In our structure, chapters are always children of book nodes. They have additional information: the number. Fortunately, in the Bible text organization, chapters only are represented by numbers and don't have any title associated with them. Therefore, we will only need the chapter number to create a chapter.

#### Minimum Structure
| Member | Description                                                                                                 |
| ------ |-------------------------------------------------------------------------------------------------------------|
| `_number` | The chapter number                                                                                          |
| Constructor | Initializes the chapter number                                                                              |
| `ToString()` | Returns a string representation of the chapter. The format of the string is: "Chapter #". e.g. "Chapter 12" |
| `GetNumber` | Returns the number of the chapter                                                                           |
| `AddVerse` | Adds a verse (a children) to the chapter.                                                                   | 



### Verse
This class is a special kind of node. It's a fourth level node to represent a verse. In our structure, verses are always children of chapter nodes. They have additional information: the number and the verse's text. 

#### Minimum Structure
| Member | Description                                                                                                        |
| ------ |--------------------------------------------------------------------------------------------------------------------|
| `_text` | The text of the verse.                                                                                             |
| `_number` | The number associated with the verse.                                                                              |
| Constructor | Initializes the object with the given text and number.                                                             |
| `GetText` | Returns the text associated with the verse.                                                                        |
| `ToString` | Returns a string representation of the verse. It follows this format: "(number) text". e.g. "(3) This is verse 3." |
| `GetNumber` | Returns the number of the verse.                                                                                   |

Example of a full verse:
```
(9) And the Lord God called Adam and said to him: “Where are you?”
```

### Bible

#### Minimum Structure
| Member | Description                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                   |
| ------ |-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| `_root` | This is a pointer to the root node of the Bible tree.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         |
| `_bibleTranslation` | A string that holds the translation of the Bible                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                              |
| Constructor | Receives an input stream (`istream& input`) that represents where the Bible is going to be read from, and a string describing the Bible Translation                                                                                                                                                                                                                                                                                                                                                                                                                                                                           |
| Destructor | Deallocates all that needs to be deallocated                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  |
| `PreOrderTraversal` | This method executes a pre-order traversal of the whole Bible tree. The parameter is the output stream where the traversal is going to be sent to. For example, it is possible to send it to the screen by putting `cout`.                                                                                                                                                                                                                                                                                                                                                                                                    |
| `Query` | Returns a list to pointers to verses. This list can contain zero, 1, or more verses. The parameter indicates the reading that the user wants to retrieve. For instance "Genesis 1:1" would retrive verse 1 from chapter 1 from the book of Genesis (No abbreviations). Another example "Exodus 4:1-5" this query will retrieve the verses 1,2,3,4,5 from chapter 4 of the book of Exodus. It is possible to send a query that cannot be processed, either because the format is wrong (":Genesis:1-0"), or because the book/chapter/verses are not found ("Luke 190:1-100"), in this case the method will return an empty list. |
| `CreateHTML` | This method will create an HTML page with the whole Bible. This HTML needs to be formated in a tree-like structure. This repository has an example [here](/html/kjv-expected.html). Below is an image of a possible way to do it. The parameter represents the output stream where the HTML page will be sent to.                                                                                                                                                                                                                                                                                                             |

HTML Page Example

![A sample HTML Output](/images/kjv-html.png)

## How to Run

I will provide a `makefile` for you. This makefile will have the ability to compile using `main.cpp` or `unit_test.cpp`.

In the example below it shows:
1. `make clean` this will delete all binary files previously compiled.
2. `make` this will build the program using `main.cpp` as the file having the function `main`. This will create an executable `bible_tree` located in the `./cmake-build-debug` directory.
3. `./cmake-build-debug/bible_tree` **If** you are using the `main.cpp` provided with the template, then the program will complain that there are missing parameters: the input file, the output html file, and the name of the translation
4. `./cmake-build-debug/bible_tree ./data/test-input.txt ./html/test-input.html "Test Input File""` this will execute the program. It will read the file `./data/test-input.txt` and will create a new file `./html/test-input.html` with the HTML representation of the file. The bible translation will be set to "Test Input File"


```shell
root@dc14b070ab1c:/development/CSC2431/bible-book-parser# make clean
rm -f cmake-build-debug/*.o cmake-build-debug/bible_tree cmake-build-debug/test
root@dc14b070ab1c:/development/CSC2431/bible-book-parser# make
g++ -g -std=c++20 -Wall -c bible_tree_node.cpp -o cmake-build-debug/bible_tree_node.o
g++ -g -std=c++20 -Wall -c book.cpp -o cmake-build-debug/book.o
g++ -g -std=c++20 -Wall -c chapter.cpp -o cmake-build-debug/chapter.o
g++ -g -std=c++20 -Wall -c verse.cpp -o cmake-build-debug/verse.o
g++ -g -std=c++20 -Wall -c bible.cpp -o cmake-build-debug/bible.o
g++ -g -std=c++20 -Wall -c main.cpp -o cmake-build-debug/main.o
g++ -g -std=c++20 -Wall cmake-build-debug/main.o cmake-build-debug/bible_tree_node.o cmake-build-debug/book.o cmake-build-debug/chapter.o cmake-build-debug/verse.o cmake-build-debug/bible.o -o cmake-build-debug/bible_tree
root@dc14b070ab1c:/development/CSC2431/bible-book-parser# ./cmake-build-debug/bible_tree
Usage: ./cmake-build-debug/bible_tree <input_file> <html_file> <translation>
root@dc14b070ab1c:/development/CSC2431/bible-book-parser# ./cmake-build-debug/bible_tree ./data/test-input.txt ./html/test-input.html "Test Input File"
Bible (Test Input File)

	Book: Volume I
		Chapter 1
			(1) Volume I 1:1    Coding is fun.
			(2) Volume I 1:2    Much, much fun.
			(3) Volume I 1:3    Is it possible to come to existence without essence ?
			(4) Volume I 1:4    A rock exists, but until someone decides what it is it does not have an essence.
		Chapter 2
			(1) Volume I 2:1    I used to regularly dream that I was able to fly.
			(2) Volume I 2:2    Tom Petty used to sing {Learning to Fly.}
			(3) Volume I 2:3    Joe Satriani plays {Flying in a blue dream.}
			(4) Volume I 2:4    Everything that is and will ever be has been conceived before anything was at all.
			(5) Volume I 2:5    What is existence?
	Book: Volume II
		Chapter 1
			(1) Volume II 1:1   The world goes round and round.
			(2) Volume II 1:2   It will eventually fall to the sun under its gravitational field.
			(3) Volume II 1:3   But before that happens, it is more likely that the sun will expand and burn the planet.
			(4) Volume II 1:4   However, we can decide that the sun will not expand, since we can decide its essence.
			(5) Volume II 1:5   In any case, it will happen in a future very far away.
		Chapter 2
			(1) Volume II 2:1   Nobody has seen an electron, therefore it does not exist.
	Book: Volume III
		Chapter 1
			(1) Volume III 1:1  I wonder if we are ever going to be able to go to another human-inhabitable planet.
root@dc14b070ab1c:/development/CSC2431/bible-book-parser#
```
In the example below it shows:
1. `make clean` described above.
2. `make test` this time the make utility will compile using the `main` from `unit_test.cpp`.
3. `./cmake-build-debug/test` the test executable does not require of command line parameters. This will execute the test and will display the tests that your program is passing. There are a total of 68 tests you need to pass.
```shell
root@dc14b070ab1c:/development/CSC2431/bible-book-parser# make clean
rm -f cmake-build-debug/*.o cmake-build-debug/bible_tree cmake-build-debug/test
root@dc14b070ab1c:/development/CSC2431/bible-book-parser# make test
g++ -g -std=c++20 -Wall -c bible_tree_node.cpp -o cmake-build-debug/bible_tree_node.o
g++ -g -std=c++20 -Wall -c book.cpp -o cmake-build-debug/book.o
g++ -g -std=c++20 -Wall -c chapter.cpp -o cmake-build-debug/chapter.o
g++ -g -std=c++20 -Wall -c verse.cpp -o cmake-build-debug/verse.o
g++ -g -std=c++20 -Wall -c bible.cpp -o cmake-build-debug/bible.o
g++ -g -std=c++20 -Wall -c unit_test.cpp -o cmake-build-debug/unit_test.o
g++ -g -std=c++20 -Wall cmake-build-debug/unit_test.o cmake-build-debug/bible_tree_node.o cmake-build-debug/book.o cmake-build-debug/chapter.o cmake-build-debug/verse.o cmake-build-debug/bible.o -o cmake-build-debug/test
root@dc14b070ab1c:/development/CSC2431/bible-book-parser# ./cmake-build-debug/
.cmake/              CMakeFiles/          Testing/             bible_book_parser    book.o               cmake_install.cmake  unit_test.o
CMakeCache.txt       Makefile             bible.o              bible_tree_node.o    chapter.o            test                 verse.o
root@dc14b070ab1c:/development/CSC2431/bible-book-parser# ./cmake-build-debug/test
TEST PASSED (Emtpy Name                                        ) Total Passed: 1
TEST PASSED (Emtpy Parent                                      ) Total Passed: 2
TEST PASSED (Emtpy ChildCount                                  ) Total Passed: 3
TEST PASSED (Nothing in position 0                             ) Total Passed: 4
TEST PASSED (Node should be root                               ) Total Passed: 5
TEST PASSED (After setting parent, should not be root          ) Total Passed: 6
TEST PASSED (One Child                                         ) Total Passed: 7
TEST PASSED (Something in position 0                           ) Total Passed: 8
TEST PASSED (Child with emtpy name                             ) Total Passed: 9
TEST PASSED (Child parent should be the parent                 ) Total Passed: 10
TEST PASSED (Dynamic Cast should be successful                 ) Total Passed: 11
TEST PASSED (Parent should be nullptr                          ) Total Passed: 12
TEST PASSED (Checking GetName                                  ) Total Passed: 13
TEST PASSED (Checking ToString                                 ) Total Passed: 14
TEST PASSED (Checking GetChildCount: No Chapters               ) Total Passed: 15
TEST PASSED (Checking GetChildCount: 2 Chapters                ) Total Passed: 16
TEST PASSED (Getting Chapter[0]                                ) Total Passed: 17
TEST PASSED (Getting Chapter[1]                                ) Total Passed: 18
TEST PASSED (Chapter[0] parent should be the book              ) Total Passed: 19
TEST PASSED (Chapter[1] parent should be the book              ) Total Passed: 20
TEST PASSED (Dynamic Cast should be successful                 ) Total Passed: 21
TEST PASSED (Parent should be the parent                       ) Total Passed: 22
TEST PASSED (Checking ToString                                 ) Total Passed: 23
TEST PASSED (Checking Number                                   ) Total Passed: 24
TEST PASSED (Checking GetChildCount: 2 Verses                  ) Total Passed: 25
TEST PASSED (Getting Verse[0]                                  ) Total Passed: 26
TEST PASSED (Getting Verse[1]                                  ) Total Passed: 27
TEST PASSED (Verse[0] parent should be the book                ) Total Passed: 28
TEST PASSED (Verse[1] parent should be the book                ) Total Passed: 29
TEST PASSED (Dynamic Cast should be successful                 ) Total Passed: 30
TEST PASSED (Parent should be nullptr                          ) Total Passed: 31
TEST PASSED (Checking GetChildCount: No children               ) Total Passed: 32
TEST PASSED (Checking GetText                                  ) Total Passed: 33
TEST PASSED (Checking GetNumber                                ) Total Passed: 34
TEST PASSED (Checking ToString                                 ) Total Passed: 35
TEST PASSED (Traversal output matched                          ) Total Passed: 36
TEST PASSED (Traversal string matched: 1                       ) Total Passed: 37
TEST PASSED (Traversal string matched: 2                       ) Total Passed: 38
TEST PASSED (Traversal string matched: 3                       ) Total Passed: 39
TEST PASSED (Traversal string matched: 4                       ) Total Passed: 40
TEST PASSED (Traversal string matched: 5                       ) Total Passed: 41
TEST PASSED (Traversal string matched: 6                       ) Total Passed: 42
TEST PASSED (Traversal string matched: 7                       ) Total Passed: 43
TEST PASSED (Traversal string matched: 8                       ) Total Passed: 44
TEST PASSED (Traversal string matched: 9                       ) Total Passed: 45
TEST PASSED (Traversal string matched: 10                      ) Total Passed: 46
TEST PASSED (Traversal string matched: 11                      ) Total Passed: 47
TEST PASSED (Traversal string matched: 12                      ) Total Passed: 48
TEST PASSED (Traversal string matched: 13                      ) Total Passed: 49
TEST PASSED (Traversal string matched: 14                      ) Total Passed: 50
TEST PASSED (Traversal string matched: 15                      ) Total Passed: 51
TEST PASSED (Traversal string matched: 16                      ) Total Passed: 52
TEST PASSED (Traversal string matched: 17                      ) Total Passed: 53
TEST PASSED (Traversal string matched: 18                      ) Total Passed: 54
TEST PASSED (Traversal string matched: 19                      ) Total Passed: 55
TEST PASSED (Traversal string matched: 20                      ) Total Passed: 56
TEST PASSED (Traversal string matched: 21                      ) Total Passed: 57
TEST PASSED (Traversal string matched: 22                      ) Total Passed: 58
TEST PASSED (Traversal string matched: 23                      ) Total Passed: 59
TEST PASSED (Traversal string matched: 24                      ) Total Passed: 60
TEST PASSED (Traversal string matched: 25                      ) Total Passed: 61
TEST PASSED (Traversal string matched: 26                      ) Total Passed: 62
- - - - Traversal Lines Passed: (26   ) - - - -
TEST PASSED (Verse Matched: 1                                  ) Total Passed: 63
TEST PASSED (Verse Matched: 2                                  ) Total Passed: 64
TEST PASSED (Verse Matched: 3                                  ) Total Passed: 65
TEST PASSED (Verse Matched, single verse query                 ) Total Passed: 66
TEST PASSED (Malformed query, empty return                     ) Total Passed: 67
TEST PASSED (Non-existing quote, empty return                  ) Total Passed: 68
root@dc14b070ab1c:/development/CSC2431/bible-book-parser#

```

### Checking for memory leaks

Below is an example on how to run your program to check for memory leaks and the expected output you should get.

```shell
root@dc14b070ab1c:/development/CSC2431/bible-book-parser# valgrind --leak-check=full ./cmake-build-debug/bible_tree ./data/test-input.txt ./html/test-input.html "My Translation"
==95== Memcheck, a memory error detector
==95== Copyright (C) 2002-2024, and GNU GPL'd, by Julian Seward et al.
==95== Using Valgrind-3.23.0 and LibVEX; rerun with -h for copyright info
==95== Command: ./cmake-build-debug/bible_tree ./data/test-input.txt ./html/test-input.html My\ Translation
==95==
Bible (My Translation)

	Book: Volume I
		Chapter 1
			(1) Volume I 1:1    Coding is fun.
			(2) Volume I 1:2    Much, much fun.
			(3) Volume I 1:3    Is it possible to come to existence without essence ?
			(4) Volume I 1:4    A rock exists, but until someone decides what it is it doesn't have an essence.
		Chapter 2
			(1) Volume I 2:1    I used to regularly dream that I was able to fly.
			(2) Volume I 2:2    Tom Petty used to sing {Learning to Fly.}
			(3) Volume I 2:3    Joe Satriani plays {Flying in a blue dream.}
			(4) Volume I 2:4    Everything that is and will ever be has been conceived before anything was at all.
			(5) Volume I 2:5    What is existence?
	Book: Volume II
		Chapter 1
			(1) Volume II 1:1   The world goes round and round.
			(2) Volume II 1:2   It will eventually fall to the sun under its gravitational field.
			(3) Volume II 1:3   But before that happens, it is more likely that the sun will expand and burn the planet.
			(4) Volume II 1:4   However, we can decide that the sun will not expand, since we can decide its essence.
			(5) Volume II 1:5   In any case, it will happen in a future very far away.
		Chapter 2
			(1) Volume II 2:1   Nobody has seen an electron, therefore it doesn't exist.
	Book: Volume III
		Chapter 1
			(1) Volume III 1:1  I wonder if we are ever going to be able to go to another human-inhabitable planet.
==95==
==95== HEAP SUMMARY:
==95==     in use at exit: 0 bytes in 0 blocks
==95==   total heap usage: 594 allocs, 594 frees, 137,880 bytes allocated
==95==
==95== All heap blocks were freed -- no leaks are possible
==95==
==95== For lists of detected and suppressed errors, rerun with: -s
==95== ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 0 from 0)
root@dc14b070ab1c:/development/CSC2431/bible-book-parser#

```

## Assessment

Most of the assessment comes from the 68 tests in the unit test. Be aware that we may use a different unit test file, or a different input file, so make sure your code is robust.

The grade will be calculated based on the following factors:
* Your code actually implements a tree
* Number of tests passed
* Programming practices
* Extra credit

To calculate your grade the following formula will be used:

$Grade=UT*(TP+EC-D)$

Where:
* $UT$ is a zero or a one. If you assignment explicitly uses a tree and it was implemented by you, then this value gets 1, 0 otherwise.
* $TP$ total unit tests passed. Out of 68.
* $EC$ Extra credit completed.
* $D$ all the deductions, these are calculated based on the programming practices discussed in class (and previous classes).

### Extra Credit

The extra credit consists in allowing the user to input queries that are a sequence of verses that spans through 2 chapters. For example Acts 3:30-4:5, would be all the verses from the book of Acts, from chapter 3 verse 30 until the end of that chapter, and then the verses 1,2,3,4, and 5 from chapter 5.

You can see the test in the last lines of `unit_test.cpp`

```c++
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
```

To activate the extra credit, before the `using` statements on `bible.h` add the line with `#define EXTRA_CREDIT` that should make the segment on `unit_test.cpp` run too.

```c++
#ifndef BIBLE_H
#define BIBLE_H

#include <iostream>

#include "verse.h"
#include "bible_tree_node.h"
using std::ostream;
// ADD HERE... make sure your extra credit works and doesn't crash the program!
#define EXTRA_CREDIT
class Bible {

```
> NOTE: You can only get the extra credit if you finish all the default requirements for this assignment.

#### Deductions
* For each infraction on good programming practices there will be a deduction of 5 points.
* If the program has a runtime error (the program crashes) there will be a deduction of 20 points.
* For each warning there will be a deduction of 5 points.
* If `valgrind` reports any errors there will be a deduction of 15 points.
* If the program does not have comment headers there will be a deduction of 5 points (check previously given code for example of header comments).
* If the program does not have comments on functions and appropriate additional comments there will be a deduction of 5 points (check previously given code for example of header comments).
* If the program does not follow instructions, for instance if you did not implement any of the requested functions, there will be a deduction of 5 points per ignored instruction
* If the program does not compile, the grade will be zero.
* If the program does not implement the tree data structure, the grade will be zero.
* If the program does not use the implemented tree, the grade will be zero.

```
 __          __              _             
 \ \        / /             (_)            
  \ \  /\  / /_ _ _ __ _ __  _ _ __   __ _ 
   \ \/  \/ / _` | '__| '_ \| | '_ \ / _` |
    \  /\  / (_| | |  | | | | | | | | (_| |
     \/  \/ \__,_|_|  |_| |_|_|_| |_|\__, |
                                      __/ |
                                     |___/ 
                                     
R E M E M B E R    T O    C H E C K    C A N V A S
F O R   P R O G R A M M I N G   P R A C T I C E S
```
> NOTE: Remember to check the Canvas Page about Programming Practices and the course coding conventions.


## Academic Integrity

This programming assignment is to be done on an **individual** basis. At the same time, it is understood that learning from your peers is valid, and you are encouraged to talk among yourselves about programming in general and current assignments in particular.  Keep in mind, however, that each individual student must do the work in order to learn.

Hence, the following guidelines are established:
* Feel free to discuss any and all programming assignments but do not allow other students to look at or copy your code. Do not give any student an electronic or printed copy of any program you write for this class.
* Gaining the ability to properly analyze common programming errors is an important experience. Do not deprive a fellow student of his/her opportunity to practice problem-solving: control the urge to show them what to do by writing the code for them.
* If you've given the assignment a fair effort and still need help, see the instructor or a lab assistant.
* If there is any evidence that a program or other written assignment was copied from another student (or from any source), neither student will receive any credit for it. This rule will be enforced.
* Protect yourself: Handle throw-away program listings carefully.
* Remember to read the Academic Integrity guidelines provided in the class syllabus.
* DO NOT copy code from any source, **ALL** the submitted code should be written by you (except the code that is given).

---

&#x2622; &#x2622; &#x2622; &#x2622; &#x2622; &#x2622; &#x2622; &#x2622; &#x2622; &#x2622; &#x2622;&#x2622; &#x2622; &#x2622; &#x2622; &#x2622; &#x2622; &#x2622; &#x2622; &#x2622; &#x2622; &#x2622;

> Note: you may only use techniques taught in class. If there is something you want to use not covered in class you will need to discuss it with your instructor. The instructor could ask you to explain any part of your code if they seem it necessary. We acknowledge the existence of Generative AI. *YOU ARE _NOT_ TO USE IT*. The use of this technology is appropriate in other contexts, but at this level of your education it will *not* help you in your professional growth. If you have any questions about this, please contact your instructor A.S.A.P.

&#x2622; &#x2622; &#x2622; &#x2622; &#x2622; &#x2622; &#x2622; &#x2622; &#x2622; &#x2622; &#x2622;&#x2622; &#x2622; &#x2622; &#x2622; &#x2622; &#x2622; &#x2622; &#x2622; &#x2622; &#x2622; &#x2622;


---

