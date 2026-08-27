NAME		= zombie

CXX		= c++
CXXFLAGS	= -Wall -Wextra -Werror -std=c++98

SRC_DIR		= srcs
INC_DIR		= includes
OBJ_DIR		= objs

SRCS		= $(SRC_DIR)/main.cpp $(SRC_DIR)/Zombie.cpp $(SRC_DIR)/newZombie.cpp $(SRC_DIR)/randomChump.cpp
OBJS		= $(OBJ_DIR)/main.o $(OBJ_DIR)/Zombie.o $(OBJ_DIR)/newZombie.o $(OBJ_DIR)/randomChump.o

INCLUDES	= -I $(INC_DIR)

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp $(INC_DIR)/Zombie.hpp
	@mkdir -p $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
