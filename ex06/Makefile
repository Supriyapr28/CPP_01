NAME		= harlFilter

CXX		= c++
CXXFLAGS	= -Wall -Wextra -Werror -std=c++98

SRC_DIR		= srcs
INC_DIR		= includes
OBJ_DIR		= objs

SRCS		= $(SRC_DIR)/main.cpp $(SRC_DIR)/Harl.cpp
OBJS		= $(OBJ_DIR)/main.o $(OBJ_DIR)/Harl.o

INCLUDES	= -I $(INC_DIR)

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp $(INC_DIR)/Harl.hpp
	@mkdir -p $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
