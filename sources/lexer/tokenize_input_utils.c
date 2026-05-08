/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenize_input_utils.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/27 10:10:30 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/19 13:42:24 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	reassign_token_ids(t_token *head)
{
	t_token	*current;
	int		new_id;

	current = head;
	new_id = 0;
	while (current)
	{
		current->id = new_id++;
		current = current->next;
	}
}

// void	prepend_echo_n_tokens(t_token **head)
// {
// 	t_token	*echo_token;
// 	t_token	*n_token;

// 	echo_token = create_node(0, "BUILTIN", "echo");
// 	if (!echo_token)
// 		return ;
// 	n_token = create_node(1, "WORD", "-n");
// 	if (!n_token)
// 		return ;
// 	n_token->next = *head;
// 	if (*head)
// 		(*head)->prev = n_token;
// 	*head = n_token;
// 	echo_token->next = *head;
// 	(*head)->prev = echo_token;
// 	*head = echo_token;
// }

// void	post_process_tokens_for_heredoc(t_token **head)
// {
// 	t_token	*current;
// 	int		is_first_token;

// 	current = *head;
// 	is_first_token = 1;
// 	while (current)
// 	{
// 		if (ft_strcmp(current->type, "INFILE") == 0 && is_first_token)
// 		{
// 			if (!current->next
// 				|| (ft_strcmp(current->next->type, "COMMAND") != 0
// 					&& ft_strcmp(current->next->type, "WORD") != 0))
// 			{
// 				prepend_echo_n_tokens(head);
// 			}
// 			break ;
// 		}
// 		is_first_token = 0;
// 		current = current->next;
// 	}
// }

void	handle_pipe_error(const char *input)
{
	if (*(input + 1) == '|')
		printf("-bash: syntax error near unexpected token `||'\n");
	else
		printf("-bash: syntax error near unexpected token `|'\n");
}

void	process_input_characters(const char **input,
	t_tokenizer_context *context)
{
	while (**input)
	{
		skip_spaces(input);
		if (**input == '\0')
			break ;
		if (**input == '"' || **input == '\'')
			handle_quoted_content(input, context);
		else
			handle_special_characters(input, context);
		if (**input == '\0' || is_space(**input))
			finalize_token(context);
	}
}
