/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/19 18:21:49 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/17 09:02:47 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	check_redirection_and_pipe_flags(t_token **token, t_data *data)
{
	if (ft_strcmp((*token)->type, "INPUT_REDIRECT") == 0
		|| ft_strcmp((*token)->type, "OUTPUT_REDIRECT") == 0
		|| ft_strcmp((*token)->type, "APPEND_REDIRECT") == 0
		|| ft_strcmp((*token)->type, "INFILE") == 0)
		data->has_redirection = 1;
	if (ft_strcmp((*token)->type, "PIPE") == 0)
		data->has_pipe = 1;
}

int	validate_command(t_command *current_cmd)
{
	if (ft_strcmp(current_cmd->argv[0], "none") == 0)
	{
		return (1);
	}
	return (0);
}

t_command	*init_new_command(int *cmd_id, t_data *data,
	t_command **command_list)
{
	t_command	*current_cmd;
	t_token		*placeholder_token;

	placeholder_token = create_node(0, "COMMAND", "none");
	if (!placeholder_token)
	{
		error(MALLOC_FAIL, -1);
		return (NULL);
	}
	current_cmd = initialize_command((*cmd_id)++, data, placeholder_token);
	if (!current_cmd)
	{
		free_tokens(&placeholder_token);
		free_command_list(command_list);
		error("Failed to initialize command", -1);
		return (NULL);
	}
	add_command_to_list(command_list, current_cmd);
	free_tokens(&placeholder_token);
	return (current_cmd);
}

void	add_command_to_list(t_command **command_list,
	t_command *current_cmd)
{
	t_command	*last_command;

	if (!*command_list)
		*command_list = current_cmd;
	else
	{
		last_command = *command_list;
		while (last_command->next)
			last_command = last_command->next;
		last_command->next = current_cmd;
	}
}

void	add_argument_to_command(t_command *command, const char *argument)
{
	int	i;

	i = 0;
	while (command->argv[i] != NULL)
		i++;
	if (command->argv[i])
		free(command->argv[i]);
	command->argv[i] = ft_strdup(argument);
	command->argv[i + 1] = NULL;
}
