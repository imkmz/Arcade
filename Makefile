##
## EPITECH PROJECT, 2025
## Arcade
## File description:
## Makefile
##

NAME	= arcade

CC	= g++
RM	= rm -f
CFLAGS	= -Wall -Wextra -Werror -std=c++17 -fPIC
LDFLAGS	= -ldl -lsfml-graphics -lsfml-window -lsfml-system

SRCDIR	= src/
COREDIR	= $(SRCDIR)core/
LIBDIR	= $(SRCDIR)lib/
GAMESDIR	= $(LIBDIR)games/
GRAPHICSDIR	= $(LIBDIR)graphics/
MENUDIR	= $(LIBDIR)menu/
INCLUDEDIR	= include/
LIBOUTPUTDIR	= lib/

CORE_SRC	= $(COREDIR)ArcadeCore.cpp \
			$(COREDIR)main.cpp \
			$(MENUDIR)Menu.cpp

OBJ	= $(CORE_SRC:.cpp=.o)

NCURSES_SRC	= $(GRAPHICSDIR)Ncurses.cpp
NCURSES_OBJ	= $(NCURSES_SRC:.cpp=.o)
NCURSES_LIB	= $(LIBOUTPUTDIR)arcade_ncurses.so

SFML_SRC	= $(GRAPHICSDIR)SFML.cpp
SFML_OBJ	= $(SFML_SRC:.cpp=.o)
SFML_LIB	= $(LIBOUTPUTDIR)arcade_sfml.so

SDL2_SRC = $(GRAPHICSDIR)Sdl2.cpp
SDL2_OBJ = $(SDL2_SRC:.cpp=.o)
SDL2_LIB = $(LIBOUTPUTDIR)arcade_sdl2.so

SNAKE_SRC	= $(GAMESDIR)Snake.cpp
SNAKE_OBJ	= $(SNAKE_SRC:.cpp=.o)
SNAKE_LIB	= $(LIBOUTPUTDIR)arcade_snake.so

MINESWEEPER_SRC	= $(GAMESDIR)Minesweeper.cpp
MINESWEEPER_OBJ	= $(MINESWEEPER_SRC:.cpp=.o)
MINESWEEPER_LIB	= $(LIBOUTPUTDIR)arcade_minesweeper.so

MENU_SRC	= $(MENUDIR)Menu.cpp
MENU_OBJ	= $(MENU_SRC:.cpp=.o)
MENU_LIB	= $(LIBOUTPUTDIR)arcade_menu.so

LIBS = $(NCURSES_LIB) $(MENU_LIB) $(SNAKE_LIB) $(MINESWEEPER_LIB) \
       $(SFML_LIB) $(SDL2_LIB)

all: create_dirs $(NAME) $(LIBS)

core: create_dirs $(NAME)

games: create_dirs $(SNAKE_LIB) $(MINESWEEPER_LIB) $(MENU_LIB)

graphicals: create_dirs $(NCURSES_LIB) $(SFML_LIB) $(SDL2_LIB)

create_dirs:
	@mkdir -p $(LIBOUTPUTDIR)

$(NAME): $(OBJ)
	$(CC) $(OBJ) -o $(NAME) $(LDFLAGS)

%.o: %.cpp
	$(CC) $(CFLAGS) -I$(INCLUDEDIR) -c $< -o $@

$(NCURSES_LIB): $(NCURSES_OBJ)
	$(CC) -shared -o $@ $^ -lncurses

$(SFML_LIB): $(SFML_OBJ)
	$(CC) -shared -o $@ $^ -lsfml-graphics -lsfml-window -lsfml-system

$(SDL2_LIB): $(SDL2_OBJ)
	$(CC) -shared -o $@ $^ -lSDL2 -lSDL2_ttf

$(SNAKE_LIB): $(SNAKE_OBJ)
	$(CC) -shared -o $@ $^

$(MENU_LIB): $(MENU_OBJ)
	$(CC) -shared -o $@ $^

$(MINESWEEPER_LIB): $(MINESWEEPER_OBJ)
	$(CC) -shared -o $@ $^

clean:
	$(RM) $(OBJ) $(NCURSES_OBJ) $(MENU_OBJ) $(SNAKE_OBJ) \
	      $(MINESWEEPER_OBJ) $(SFML_OBJ) $(SDL2_OBJ)

fclean: clean
	$(RM) $(NAME) $(LIBS)
	$(RM) -r $(LIBOUTPUTDIR)

re: fclean all

.PHONY: all clean fclean re create_dirs