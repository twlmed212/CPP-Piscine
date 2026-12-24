CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98 -g

NAME = Span

SRC = main.cpp Span.cpp
HEADERS = Span.hpp Span.tpp
OBJ = $(SRC:.cpp=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -o $(NAME)

%.o : %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ)
fclean: clean
	rm -rf $(NAME)
re: fclean all

.PHONY: re fclean clean all
