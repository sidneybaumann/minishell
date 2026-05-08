/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/12 18:39:20 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/19 14:15:02 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <stdio.h>
# include "readline/readline.h" 
# include "readline/history.h"
# include <unistd.h>
# include <stdlib.h>	
# include <sys/wait.h>
# include <sys/types.h>
# include <dirent.h>
# include <sys/stat.h>
# include <sys/ioctl.h>
# include <stdlib.h>
# include <termios.h>
# include <term.h>
# include <string.h>
# include <signal.h>
# include <limits.h>
# include <errno.h>
# include <fcntl.h> 	
# include <stdbool.h>
# include <stdarg.h>
# include "../libft/libft.h" 	

/******************************
*	    GLOBAL VARIABLE	      *
******************************/

extern int				g_last_exit_status;

/******************************
*			MACROS			  *
******************************/

# define SYNTAX_ERR		"-bash: syntax error near unexpected token"
# define UNEXPECTED_EOF "bash: unexpected EOF while looking for matching `\"'\n"
# define EOF_INTERRUPT	"bash: syntax error: unexpected end of file\n"
# define NO_FILE 		"bash : No such file or directory\n"
# define PIPE_ERR 		"bash: could not create pipe\n"
# define FORK_ERR 		"bash: fork failed\n"
# define WRITE_FAIL 	"write failed\n"
# define NO_CMD			"bash: command not found\n"
# define NO_PERM 		"bash: permission denied\n"
# define OPEN_FAIL 		"could not open the file\n"
# define DUP_ERR 		"minishell: failed to duplicate\n"
# define MALLOC_FAIL 	"minishell: malloc failed\n"
# define STRDUP_FAIL	"minishell: strdup failed\n"
# define REALLOC_FAIL	"minishell: realloc failed\n"
# define CALLOC_FAIL	"minishell: calloc failed\n"
# define MEM_ERR 		"minishell: no space left on device\n"

/******************************
*			ENUMS    	  	  *
******************************/

enum e_token_type
{
	COMMAND,
	BUILTIN,
	FILENAME,
	DELIMITER,
	STRING,
	INPUT_REDIRECT,
	HEREDOC,
	OUTPUT_REDIRECT,
	APPEND_REDIRECT,
	PIPE,
};

enum e_quoting_status
{
	DEFAULT,
	SINGLE,
	SINGLE_IN_DOUBLE,
	DOUBLE
};

/******************************
*			STRUCTS    	  	  *
******************************/

typedef struct s_data	t_data;
typedef struct s_token
{
	char			*content;
	char			*type;
	int				id;
	int				is_heredoc_string;
	struct s_token	*prev;
	struct s_token	*next;
}	t_token;

typedef struct s_heredoc_data
{
	char	*delimiter;
	bool	is_quoted;
}	t_heredoc_data;

typedef struct s_tokenizer_state
{
	char			*token;
	size_t			token_size;
}	t_tokenizer_state;

typedef struct s_tokenizer_context
{
	int					id;
	char				*type;
	t_tokenizer_state	state;
	t_token				**head;
}	t_tokenizer_context;

typedef struct s_expansion_ctx
{
	char			**ptr;
	char			**write_ptr;
	char			**result;
	size_t			*result_size;
}	t_expansion_ctx;

typedef struct s_command
{
	int					cmd_id;
	int					nb_cmds;
	char				**argv;
	int					infile;
	int					outfile;
	int					is_pipe;
	struct s_command	*prev;
	struct s_command	*next;
	t_data				*data;
}	t_command;

typedef struct s_data
{
	t_token		*token;
	char		*user_input;
	char		*more_input;
	int			in_double_quotes;
	int			in_single_quotes;
	char		**env;
	char		*pwd;
	char		*oldpwd;
	char		*last_arg;
	int			has_redirection;
	int			has_pipe;
	char		**exported_vars;
	t_command	*cmd;
}	t_data;

/******************************
*			FUNCTIONS    	  *
******************************/

// main
int				read_continued_input(t_data *data);
int				handle_multiline(t_data *data);
void			prompt(t_data *data);
int				prepare_user_input(t_data *data);
int				validate_user_input(t_data *data);
void			process_input(t_data *data);

// dev_random
void			update_last_argument_and_env(t_data *data);
char			*find_dev_random_pos(char *user_input);
void			replace_dev_random_in_user_input(char **user_input);

// signals
void			set_echoctl(int enable, struct termios *original_termios);
void			set_signals(int handler_number,
					struct termios *original_termios);
void			reset_terminal_settings(struct termios *original_termios);
void			signal_handler(int sig);
void			signal_handler_process(int sig);
void			signal_handler_quotes(int sig);
int				handle_eof(t_data *data);

// initialisation
void			init_infile(t_command *command);
void			init_outfile(t_command *command);
t_command		*initialize_command(int cmd_id, t_data *data, t_token *head);
void			initialize_data(t_data *data, char **env);
void			initialize_context(t_tokenizer_context *context,
					t_token **head);

// status
int				is_space(char c);
int				is_operator_char(char c);
int				is_whitespace_only(const char *str);

// builtins
int				is_builtin(const char *token);
void			initialize_builtin_commands(const char *builtin_commands[8]);
void			update_type(t_token *head);

// builtin commands
void			pwd_builtin(void);
void			echo_builtin(t_command *command);
void			exit_builtin(t_command *command);
void			export_builtin(t_data *data, const char *arg);
void			cd_builtin(t_data *data, const char *path);
void			unset_builtin(t_data *data, const char *name);
void			env_builtin(t_data *data);

// utils
void			skip_spaces(const char **str);
int				get_number_of_commands(t_command *command_list);
char			*classify_token(char *token);
void			usage(int ac, char **av);

// debugging
void			print_env(char **env);
void			print_2d_array(char **arr);
void			print_linked_list(t_token *list);
void			print_number_tokens(t_data *data);
void			find_operator(t_data *data);
int				check_consecutive_operators(const char **input,
					const char *start, size_t *length);

// error management
int				error(char *text, int code);
void			error_exit(char *text, int code);
void			check_open_fail(void);

// memory management
void			free_tokens(t_token **head);
void			free_data(t_data *data);
void			free_command_list(t_command **command_list);
void			free_tokenizer_context(t_tokenizer_context *context);
void			free_resources(char **cmd, char *path, int **pipes,
					t_command *data);
void			cleanup(t_data *data);
void			*ft_realloc(void *ptr, size_t new_size);
void			free_additional_fields(t_data *data);
void			free_paths(t_data *data);
void			free_exported_vars(t_data *data);
void			free_env(t_data *data);
void			free_user_input(t_data *data);

// quote management
int				check_quotes(t_data *data);
int				quote_status(int status, const char *str, int i);
int				is_quote(char c);
int				handle_quotes(t_data *data, t_expansion_ctx *ctx);

// tokenization
int				tokenize_input(const char *input, t_token **head, t_data *data);
void			process_quoted_content(const char **input,
					t_tokenizer_state *state);
void			process_unquoted_content(const char **input,
					t_tokenizer_context *context);
void			append_separate_token(t_tokenizer_context *context,
					const char *start, size_t length);
int				finalize_token(t_tokenizer_context *context);
void			handle_empty_strings(t_token *new_node,
					t_token **head, int *id);
void			update_command_type(t_token **current, int *command_found);
void			finalize_last_token(t_tokenizer_context *context);
void			post_process_tokens_for_heredoc(t_token **head);
void			reassign_token_ids(t_token *head);
void			process_input_characters(const char **input,
					t_tokenizer_context *context);
void			handle_special_characters(const char **input,
					t_tokenizer_context *context);

// environment
void			update_env_var(t_data *data, const char *name,
					const char *value);
void			add_env_variable(t_data *data, const char *arg);
void			update_env_variable(t_data *data, const char *arg);

// update environment
void			create_env_entry(char **env_entry, const char *name,
					const char *value);
int				replace_existing_var(t_data *data, const char *name,
					const char *env_entry, size_t name_len);
void			update_env_var(t_data *data, const char *name,
					const char *value);

// execution
int				process_command(t_data *data);
int				execute_builtin_commands(t_data *data, t_command *command);
int				minishell_execve(t_command *data);
void			handle_quotes_and_vars_new(t_data *data);

// parsing 
int				parse_tokens_into_commands(t_token *head,
					t_command **command_list, t_data *data);
void			check_redirection_and_pipe_flags(t_token **token, t_data *data);
int				validate_command(t_command *current_cmd);
t_command		*init_new_command(int *cmd_id, t_data *data,
					t_command **command_list);
void			add_argument_to_command(t_command *command,
					const char *argument);
void			add_command_to_list(t_command **command_list,
					t_command *current_cmd);
int				process_cmd_tokens(t_token **token, t_command *current_cmd,
					t_data *data, int *cmd_assigned);
void			assign_command_if_needed(t_token *token, t_command *current_cmd,
					int *cmd_assigned);

// expansion
void			check_and_handle_input(char **input);
void			replace_env_variables(t_data *data, char **input);
void			handle_variables(t_data *data);
void			update_last_argument(t_data *data, char *last_arg);
void			expand_exit_status(t_expansion_ctx *ctx);
char			*expand_dollar(const char *input, t_data *data);

// var_expander.c 
t_expansion_ctx	init_expansion_ctx(char **ptr, char **write_ptr,
					char **result, size_t *result_size);
int				validate_expansion_ctx(t_expansion_ctx *ctx);
void			resize_result_buffer(char **result,
					size_t *result_size, char **write_ptr);
void			process_character(t_data *data, t_expansion_ctx *ctx);
void			process_input_with_ctx(t_data *data, char **input_copy,
					char **result, size_t *result_size);

// var_expander_utils
void			expand_env_variable(t_data *data, t_expansion_ctx *ctx);
void			handle_var_expansion(t_data *data, t_expansion_ctx *ctx);
char			*allocate_result_buffer(const char *input_copy,
					size_t *result_size);
int				minishell_exit(int status);
void			expand_last_argument(t_data *data, t_expansion_ctx *ctx);
void			expand_env_variable(t_data *data, t_expansion_ctx *ctx);
void			expand_tilde(t_data *data, t_expansion_ctx *ctx);

// linked list
t_token			*create_node(int id, const char *type, const char *content);
void			append_node(t_token **head, t_token *new_node);

// heredoc
void			set_pipe_and_fork(int fd[2], pid_t *pid);
int				get_heredoc_fd(char *here_doc_string);
char			*get_heredoc_str(char *limiter, t_data *data);
void			prioritize_heredoc(t_command **current_command, pid_t pid);
char			*append_with_newline(char *dest, const char *src);
char			*process_heredoc_content(t_token *delimiter, t_data *data);
t_heredoc_data	extract_delimiter(const t_token *delimiter);
int				create_heredoc_fd(const char *heredoc_content);
void			update_heredoc_token(t_token *current, int fd,
					t_token **head, t_token *delimiter);
void			handle_quoted_content(const char **input,
					t_tokenizer_context *context);

// pipes
void			create_pipe(t_command *data, int i, int **pipes);
void			create_children(t_command *data, int i,
					int **pipes, pid_t *pid);
void			child_process(int i, t_command *data, int **pipes);
void			close_pipe(t_command *data, int i, int **pipes);
void			append_tokens_to_list(t_token **token_list,
					t_token *new_tokens);
void			handle_pipe_token(const char **input,
					t_tokenizer_context *context);
void			handle_pipe_error(const char *input);

// get functions
void			my_getcwd(t_data *data, char *prompt, char *cwd);
char			*get_path(char *cmd, t_data *data);
char			**get_env(char **env);
char			*my_getenv(t_data *data, const char *name);
void			get_env_variable_name(char **ptr, char *var_name);

// redirections
void			setup_redirections(int index, t_command *data, int **pipes);
void			standin_redirections(int index, t_command *data, int **pipes);
void			standout_redirections(int index, t_command *data, int **pipes);
int				handle_input_redirection(t_token **head,
					t_command *current_command, int is_heredoc);
int				handle_output_redirection(t_token **head,
					t_command *current_command, int is_append);
void			manage_input(int index, int **pipes, t_command *command);
void			manage_output(int index, int **pipes, int num_cmds,
					t_command *command);
void			handle_pipe(t_command *current_command);
void			handle_pipes(int index, int **pipes, int num_cmds,
					t_command *command);

// handling free_command_list
void			free_command_list(t_command **command_list);
void			free_command_argv(t_command *command);
void			ultimate_free(t_data *data, t_command **command_list,
					t_token **token_list);

// heredocs
void			handle_standalone_heredoc(t_token **head, t_data *data);
void			process_heredocs_in_list(t_command *command_list, t_data *data);
int				is_heredoc_isolated(t_token *prev_token, t_token *next_token);
int				is_valid_heredoc_pair(t_token *current);
int				handle_heredoc_token(t_tokenizer_context *context,
					t_data *data);

// other
void			update_cmd_list(t_data *data, t_command *command_list);
void			execute_command_list(t_data *data, t_command *command_list);
void			create_echo_n(t_token **head, t_token *current,
					t_token *prev_token);
int				minishell(t_command *command);
void			child_process(int i, t_command *command, int **pipes);
int				is_pipeline_incomplete(t_token *head);
int				prompt_for_more_input(t_token **token_list, t_data *data);
int				handle_nonexistent_commands(t_command *command);
int				minishell_execve(t_command *command);
void			initialize_token_state(t_tokenizer_state *state);
void			handle_non_operator_sequence(const char **input,
					t_tokenizer_state *state, char **type);
void			handle_operator_sequence(const char **input,
					t_tokenizer_context *context);

#endif