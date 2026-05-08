#SETUP
NAME = minishell
CC = gcc
CFLAGS = -Wall -Wextra -Werror
RM = rm -f

HEADER_SRCS		=		include/minishell.h
HEADER			=		$(HEADER_SRCS)

MAIN_DIR		=		sources/
SRC				=		main/main.c main/multiline_input.c main/prompt.c \
						builtins/builtins.c builtins/echo_builtin.c builtins/pwd_builtin.c builtins/exit_builtin.c \
						builtins/export_builtin.c builtins/cd_builtin.c builtins/unset_builtin.c builtins/env_builtin.c \
						debugging/error_management.c debugging/memory_management.c debugging/free_data.c \
						debugging/free_commands.c \
						lexer/tokens.c lexer/linked_list.c lexer/quote_management.c lexer/update_command_type.c \
						lexer/tokenize_input.c lexer/tokenize_input_utils.c lexer/finalize_token.c \
						lexer/handle_heredoc.c lexer/free_tokenizer.c lexer/process_unquoted_text.c \
						signals/signal.c signals/signal_handlers.c \
						env/environment.c env/update_env.c execution/commands_management.c execution/dev_random.c \
						execution/child_process.c execution/tokens_management.c execution/tokens_processing.c execution/commands_external.c \
						execution/pipes.c execution/pipes_utils.c execution/heredoc.c execution/process_command.c \
						execution/heredoc_utils.c execution/more_input.c execution/minishell_core.c \
						parser/parsing.c parser/parsing_utils.c parser/init_commands.c parser/process_command_tokens.c \
						expansion/var_expander.c expansion/last_argument.c expansion/tilde_expansion.c expansion/exit_status.c \
						initialisations/init.c expansion/var_expander_utils.c\
						redirections/redirections.c redirections/redirections_utils.c \
						utils/utils.c utils/quote_management.c utils/status.c utils/get_functions.c utils/get_functions2.c

MAIN			=		$(addprefix $(MAIN_DIR), $(SRC))
OBJ_M			=		$(MAIN:.c=.o)

LIBFT_DIR		=		libft/
LIBFT			=		$(LIBFT_DIR)libft.a

#COMMANDS
all:			$(NAME) $(LIBFT)

%.o: %.c $(HEADER) Makefile
				@${CC} ${CFLAGS} -g -c $< -o $@

$(LIBFT):		
				@make -C $(LIBFT_DIR)

HOMEBREW_PREFIX := $(HOME)/homebrew/opt/readline

$(NAME): $(LIBFT) $(OBJ_M)
	@$(CC) $(CFLAGS) $(OBJ_M) -L$(LIBFT_DIR) -lft -o $(NAME) \
	-I$(HOMEBREW_PREFIX)/include -L$(HOMEBREW_PREFIX)/lib -lreadline -lncurses
	@printf "$(GREEN)$(NAME) created!$(DEFAULT)\n"

clean:			
				@$(RM) $(OBJ_M)
				@$(RM) $(OBJ_B)
				@make clean -C $(LIBFT_DIR) 
				@printf "$(YELLOW)object files deleted!$(DEFAULT)\n"

fclean:			clean
				@$(RM) $(NAME)
				@printf "$(RED)minishell deleted!$(DEFAULT)\n"
				@$(RM) $(LIBFT)
				@printf "$(GREEN)libft.a deleted!$(DEFAULT)\n"

re:				fclean all

debug: 			$(LIBFT) $(OBJ_M)
				@$(CC) -g $(OBJ_M) -L$(LIBFT_DIR) -lft -o $(NAME)

.PHONY:			all clean fclean bonus re

#COLORS
RED = \033[1;31m
GREEN = \033[1;32m
YELLOW = \033[1;33m
DEFAULT = \033[0m