/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   update_command_type.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/27 09:44:09 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/19 13:42:51 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static void	handle_word_if_command_found(t_token *temp)
{
	if (ft_strcmp(temp->type, "WORD") == 0)
	{
		if (temp->type)
			free(temp->type);
		temp->type = ft_strdup("WORD");
	}
}

static void	handle_empty_string_command(t_token *temp, int *command_found)
{
	if (ft_strcmp(temp->type, "EMPTY_STRING") == 0
		&& (!temp->prev || ft_strcmp(temp->prev->type, "PIPE") == 0))
	{
		if (temp->type)
			free(temp->type);
		temp->type = ft_strdup("COMMAND");
		*command_found = 1;
	}
}

static void	handle_word_or_string_command(t_token *temp, int *command_found)
{
	if (ft_strcmp(temp->type, "WORD") == 0
		|| ft_strcmp(temp->type, "STRING") == 0)
	{
		if (!*command_found)
		{
			if (temp->type)
				free(temp->type);
			if (is_builtin(temp->content))
				temp->type = ft_strdup("BUILTIN");
			else
				temp->type = ft_strdup("COMMAND");
			*command_found = 1;
		}
	}
}

static void	handle_builtin_followed_by_command(t_token *temp)
{
	if (temp->prev && (ft_strcmp(temp->prev->type, "BUILTIN") == 0
			|| ft_strcmp(temp->prev->type, "COMMAND") == 0)
		&& ft_strcmp(temp->type, "COMMAND") == 0)
	{
		if (temp->type)
			free(temp->type);
		temp->type = ft_strdup("WORD");
	}
}

void	update_command_type(t_token **current, int *command_found)
{
	t_token	*temp;

	temp = *current;
	if (!temp)
		return ;
	if (*command_found)
	{
		handle_word_if_command_found(temp);
		return ;
	}
	handle_empty_string_command(temp, command_found);
	if (*command_found)
		return ;
	handle_word_or_string_command(temp, command_found);
	handle_builtin_followed_by_command(temp);
}
