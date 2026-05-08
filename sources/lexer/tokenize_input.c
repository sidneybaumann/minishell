/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenize_input.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/27 10:08:20 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/19 13:42:29 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	handle_special_characters(const char **input,
	t_tokenizer_context *context)
{
	if (*(*input) == '|')
		handle_pipe_token(input, context);
	else
		process_unquoted_content(input, context);
}

int	process_heredoc(t_token *delimiter, t_data *data)
{
	char	*heredoc_content;
	int		fd;

	heredoc_content = process_heredoc_content(delimiter, data);
	if (!heredoc_content)
		return (-1);
	fd = create_heredoc_fd(heredoc_content);
	free(heredoc_content);
	return (fd);
}

int	handle_heredoc_token(t_tokenizer_context *context, t_data *data)
{
	t_token	*current;
	t_token	*delimiter;
	int		fd;

	current = *(context->head);
	while (current)
	{
		if (ft_strcmp(current->type, "HEREDOC") == 0)
		{
			delimiter = current->next;
			if (!delimiter || ft_strcmp(delimiter->type, "DELIMITER") != 0)
			{
				printf("bash: syntax error near unexpected token `newline'\n");
				return (1);
			}
			fd = process_heredoc(delimiter, data);
			if (fd == -1)
				return (free_tokenizer_context(context), 42);
			update_heredoc_token(current, fd, context->head, delimiter);
		}
		current = current->next;
	}
	return (0);
}

int	finalize_token_list(t_tokenizer_context *context,
	t_token **head, t_data *data)
{
	int	res;

	finalize_last_token(context);
	update_type(*context->head);
	if (handle_heredoc_token(context, data) == 42)
		return (42);
	res = is_pipeline_incomplete(*head);
	if (res == 1)
	{
		if (prompt_for_more_input(head, data) != 0)
			return (42);
	}
	else if (res == 69)
	{
		free(data->user_input);
		data->user_input = NULL;
		free(context->type);
		free(context->state.token);
		free_tokens(head);
		return (69);
	}
	reassign_token_ids(*head);
	free(context->type);
	free(context->state.token);
	return (0);
}

int	tokenize_input(const char *input,
	t_token **head, t_data *data)
{
	t_tokenizer_context	context;
	int					res;

	initialize_context(&context, head);
	skip_spaces(&input);
	if (*input == '|')
	{
		handle_pipe_error(input);
		free_tokenizer_context(&context);
		g_last_exit_status = 258;
		*head = NULL;
		return (1);
	}
	process_input_characters(&input, &context);
	res = finalize_token_list(&context, head, data);
	if (res == 42)
	{
		free(data->user_input);
		free_tokens(head);
		free_tokenizer_context(&context);
		return (42);
	}
	else if (res == 69)
		return (69);
	return (0);
}
