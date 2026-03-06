NAME		= minishell

CC			= gcc
CFLAGS		= -Wall -Wextra -Werror
INCLUDES	= -I./includes
LIBS		= -lreadline

SRCS		= src/main.c \
			  src/init.c \
			  src/parser.c \
			  src/execute.c \
			  src/builtins.c \
			  src/builtins_cd.c \
			  src/env_utils.c \
			  src/process.c \
			  src/ft_utils.c \
			  src/free.c

OBJS		= $(SRCS:.c=.o)

all:		$(NAME)

$(NAME):	$(OBJS)
			$(CC) $(OBJS) $(LIBS) -o $(NAME)

%.o:		%.c
			$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
			rm -f $(OBJS)

fclean:		clean
			rm -f $(NAME)

re:			fclean all

norm:
			norminette $(SRCS) includes/minishell.h

.PHONY:		all clean fclean re norm