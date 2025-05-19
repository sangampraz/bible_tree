
CFLAGS = -g -std=c++20 -Wall
CC = g++
BUILD_DIR = cmake-build-debug
EXECUTABLE = bible_tree
TEST_EXE = test

bible_tree:	tree_node book chapter verse bible main
	$(CC) $(CFLAGS) $(BUILD_DIR)/main.o $(BUILD_DIR)/bible_tree_node.o $(BUILD_DIR)/book.o $(BUILD_DIR)/chapter.o $(BUILD_DIR)/verse.o $(BUILD_DIR)/bible.o -o $(BUILD_DIR)/$(EXECUTABLE)

tree_node:	bible_tree_node.cpp bible_tree_node.h
	$(CC) $(CFLAGS) -c bible_tree_node.cpp -o $(BUILD_DIR)/bible_tree_node.o

book:	book.cpp book.h bible_tree_node.h
	$(CC) $(CFLAGS) -c book.cpp -o $(BUILD_DIR)/book.o

chapter:	chapter.cpp chapter.h bible_tree_node.h
	$(CC) $(CFLAGS) -c chapter.cpp -o $(BUILD_DIR)/chapter.o

verse:	verse.cpp verse.h bible_tree_node.h
	$(CC) $(CFLAGS) -c verse.cpp -o $(BUILD_DIR)/verse.o

bible:	tree_node book chapter verse bible.cpp bible.h
	$(CC) $(CFLAGS) -c bible.cpp -o $(BUILD_DIR)/bible.o

main:	bible_tree_node.h book.h chapter.h verse.h bible.h main.cpp
	$(CC) $(CFLAGS) -c main.cpp -o $(BUILD_DIR)/main.o

test:	 tree_node book chapter verse bible utest
	$(CC) $(CFLAGS) $(BUILD_DIR)/unit_test.o $(BUILD_DIR)/bible_tree_node.o $(BUILD_DIR)/book.o $(BUILD_DIR)/chapter.o $(BUILD_DIR)/verse.o $(BUILD_DIR)/bible.o -o $(BUILD_DIR)/$(TEST_EXE)

utest:	bible_tree_node.h book.h chapter.h verse.h bible.h unit_test.cpp
	$(CC) $(CFLAGS) -c unit_test.cpp -o $(BUILD_DIR)/unit_test.o


clean:
	rm -f $(BUILD_DIR)/*.o $(BUILD_DIR)/$(EXECUTABLE) $(BUILD_DIR)/$(TEST_EXE)