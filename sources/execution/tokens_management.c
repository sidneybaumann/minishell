/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens_management.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/17 14:34:35 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/13 10:46:48 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	is_heredoc_isolated(t_token *prev_token, t_token *next_token)
{
	return ((!prev_token
			|| (ft_strcmp(prev_token->type, "COMMAND") != 0
				&& ft_strcmp(prev_token->type, "WORD") != 0
				&& ft_strcmp(prev_token->type, "HEREDOC") != 0))
		&& (!next_token || (ft_strcmp(next_token->type, "COMMAND") != 0
				&& ft_strcmp(next_token->type, "WORD") != 0
				&& ft_strcmp(next_token->type, "HEREDOC") != 0)));
}

int	is_valid_heredoc_pair(t_token *current)
{
	return (ft_strcmp(current->type, "HEREDOC") == 0 && current->next
		&& ft_strcmp(current->next->type, "DELIMITER") == 0);
}

// void	append_token_list(t_token **token_list, t_token *new_tokens)
// {
// 	t_token	*current;

// 	if (!*token_list)
// 	{
// 		*token_list = new_tokens;
// 		return ;
// 	}
// 	current = *token_list;
// 	while (current->next)
// 		current = current->next;
// 	current->next = new_tokens;
// 	if (new_tokens)
// 		new_tokens->prev = current;
// 	free_tokens(token_list);
// }

void	create_echo_n(t_token **head, t_token *current, t_token *prev_token)
{
	t_token		*echo_token;
	t_token		*n_token;

	echo_token = create_node(0, "BUILTIN", "echo");
	n_token = create_node(0, "WORD", "-n");
	if (current == *head)
		*head = echo_token;
	else
	{
		prev_token->next = echo_token;
		echo_token->prev = prev_token;
	}
	echo_token->next = n_token;
	n_token->prev = echo_token;
	n_token->next = current;
	current->prev = n_token;
}

void	print_tokens(t_token *head)
{
	t_token	*current;

	current = head;
	printf("Tokens:\n");
	while (current)
	{
		printf("Type: %s, Content: %s\n", current->type, current->content);
		current = current->next;
	}
	printf("End of tokens\n");
}
