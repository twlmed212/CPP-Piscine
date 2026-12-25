CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98

NAME = MutantStack

SRC = main.cpp MutantStack.cpp
HEADERS = MutantStack.hpp
OBJ = $(SRC:.cpp=.o)

all: $(NAME)

$(NAME) : $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -o $(NAME)

%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ)
fclean: clean
	rm -rf $(NAME)

re : fclean all

.PHONY: re fclean clean all