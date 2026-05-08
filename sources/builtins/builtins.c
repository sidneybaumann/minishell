/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/06 09:59:59 by fsan-vic          #+#    #+#             */
/*   Updated: 2024/12/18 08:33:30 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	initialize_builtin_commands(const char *builtin_commands[8])
{
	builtin_commands[0] = "cd";
	builtin_commands[1] = "echo";
	builtin_commands[2] = "exit";
	builtin_commands[3] = "help";
	builtin_commands[4] = "pwd";
	builtin_commands[5] = "export";
	builtin_commands[6] = "unset";
	builtin_commands[7] = "env";
}

int	is_builtin(const char *token)
{
	int			i;
	const char	*builtin_commands[8];

	i = 0;
	initialize_builtin_commands(builtin_commands);
	while (i < 8)
	{
		if (ft_strcmp(token, builtin_commands[i]) == 0)
			return (1);
		i++;
	}
	return (0);
}

void	update_redirection_types(t_token **current)
{
	if ((*current)->prev && (
			ft_strcmp((*current)->prev->type, "INPUT_REDIRECT") == 0
			|| ft_strcmp((*current)->prev->type, "OUTPUT_REDIRECT") == 0
			|| ft_strcmp((*current)->prev->type, "APPEND_REDIRECT") == 0))
	{
		if ((*current)->type)
			free((*current)->type);
		(*current)->type = ft_strdup("FILE");
	}
	else if ((*current)->prev
		&& ft_strcmp((*current)->prev->type, "HEREDOC") == 0)
	{
		if (ft_strcmp((*current)->type, "STRING") == 0)
			(*current)->is_heredoc_string = 1;
		else
			(*current)->is_heredoc_string = 0;
		if ((*current)->type)
			free((*current)->type);
		(*current)->type = ft_strdup("DELIMITER");
	}
}

void	update_type(t_token *head)
{
	t_token	*current;
	int		command_found;

	current = head;
	command_found = 0;
	while (current != NULL)
	{
		if (ft_strcmp(current->type, "PIPE") == 0)
		{
			command_found = 0;
			current = current->next;
			continue ;
		}
		update_redirection_types(&current);
		if (!current)
			break ;
		if (!command_found)
			update_command_type(&current, &command_found);
		current = current->next;
	}
}
