/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens_processing.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/17 14:34:35 by sbaumann          #+#    #+#             */
/*   Updated: 2024/11/26 19:29:52 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	handle_consec_hd(t_token **current, t_token *prev_token, int *in_consec_hds)
{
	if (prev_token && ft_strcmp(prev_token->type, "COMMAND") == 0)
	{
		*current = (*current)->next->next;
		*in_consec_hds = 1;
		return (1);
	}
	return (0);
}

void	handle_isolated_heredoc(t_token **head, t_token *current,
	int *in_consecutive_heredocs)
{
	int	heredoc_isolated;

	heredoc_isolated = is_heredoc_isolated(current->prev, current->next->next);
	if (heredoc_isolated && !(*in_consecutive_heredocs))
	{
		create_echo_n(head, current, current->prev);
		*in_consecutive_heredocs = 1;
	}
	else
		*in_consecutive_heredocs = 0;
}

void	handle_standalone_heredoc(t_token **head, t_data *data)
{
	t_token	*current;
	int		in_consec_hds;

	current = *head;
	in_consec_hds = 0;
	printf("user input : %s\n", data->user_input);
	while (current)
	{
		if (is_valid_heredoc_pair(current))
		{
			if (handle_consec_hd(&current, current->prev, &in_consec_hds))
				continue ;
			handle_isolated_heredoc(head, current, &in_consec_hds);
			current = current->next->next;
			continue ;
		}
		in_consec_hds = 0;
		current = current->next;
	}
}
