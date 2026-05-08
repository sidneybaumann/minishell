/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipes_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/20 20:31:52 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/18 16:48:13 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

// bool	is_pipeline_incomplete(t_token *head)
// {
// 	t_token	*current;

// 	if (!head)
// 		return (false);
// 	current = head;
// 	while (current->next != NULL)
// 		current = current->next;
// 	if (ft_strcmp(current->type, "PIPE") == 0)
// 		return (true);
// 	return (false);
// }

int	is_pipeline_incomplete(t_token *head)
{
	t_token	*current;

	if (!head)
		return (false);
	current = head;
	while (current != NULL)
	{
		if (ft_strcmp(current->type, "PIPE") == 0)
		{
			if (current->next && ft_strcmp(current->next->type, "PIPE") == 0)
			{
				printf("-bash: syntax error near unexpected token `|`\n");
				g_last_exit_status = 258;
				return (69);
			}
			if (current->next == NULL)
				return (true);
		}
		current = current->next;
	}
	return (false);
}

void	append_tokens_to_list(t_token **token_list, t_token *new_tokens)
{
	t_token	*current;
	t_token	*next;

	current = new_tokens;
	while (current)
	{
		next = current->next;
		current->next = NULL;
		if (!current->content)
		{
			free_tokens(&new_tokens);
			return ;
		}
		append_node(token_list, current);
		current = next;
	}
}
