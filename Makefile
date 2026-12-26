NAME = ft_malcolm

LIBFT = libft

INCLUDES = includes

SOURCES_DIR = sources
SOURCES = main.c parsing.c interface.c server.c init.c signal.c bonus_parsing.c printing.c

OBJECTSDIR = ./.objects
OBJECTS = $(addprefix $(OBJECTSDIR)/, $(SOURCES:.c=.o))

CC = cc
CFLAGS = -g -Wall -Wextra -Werror -pedantic

DEPFILES = $(OBJECTS:.o=.d)

all: $(NAME)

$(NAME): $(OBJECTS)
	make --no-print-directory -C $(LIBFT)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJECTS) -I.$(INCLUDES) -L./$(LIBFT) -lft


$(OBJECTSDIR):
	mkdir -p $(OBJECTSDIR)

$(OBJECTSDIR)/%.o:$(SOURCES_DIR)/%.c | $(OBJECTSDIR)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(DEPFILES)

clean:
	make clean --no-print-directory -C $(LIBFT)
	rm -rf $(OBJECTSDIR)

fclean: clean
	make fclean --no-print-directory -C $(LIBFT)
	rm -rf $(NAME) $(OBJECTSDIR)

re: fclean all

.PHONY: all clean fclean re