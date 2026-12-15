CXX     = clang++
CXXFLAGS = -std=c++20 -Wall -Wextra -I inc

NAME    = matrix
SRC     = src/main.cpp

all: $(NAME)

$(NAME): $(SRC) $(wildcard inc/*.hpp)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(NAME)

clean:
	rm -f $(NAME)

re: clean all

.PHONY: all clean re
