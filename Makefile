CC := gcc
CFLAGS := -Wall -Wextra -Wuninitialized -Werror -std=c++20 -lstdc++
GTEST_LIBS := -lgtest_main -lgtest
EXECUTABLE := test

SRC_LIST_TEST   := list_tests.cc
SRC_VECTOR_TEST := vector_tests.cc

.PHONY: all test test_list test_vector clang clean

all: test

test: test_list test_vector

test_list:
	$(CC) $(CFLAGS) $(SRC_LIST_TEST) $(GTEST_LIBS) -o $(EXECUTABLE)_list
	./$(EXECUTABLE)_list

test_vector:
	$(CC) $(CFLAGS) $(SRC_VECTOR_TEST) $(GTEST_LIBS) -o $(EXECUTABLE)_vector
	./$(EXECUTABLE)_vector

clang:
	clang-format -n --style=Google *.cc *.h

clang_fix:
	clang-format -i --style=Google *.cc *.h

clean:
	rm -rf test_list test_vector