/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_commands.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 08:51:29 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/18 08:53:28 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	free_command_argv(t_command *command)
{
	int	i;

	if (command->argv)
	{
		i = 0;
		while (command->argv[i] != NULL)
		{
			free(command->argv[i]);
			i++;
		}
		free(command->argv);
	}
}

void	free_command_files(t_command *command)
{
	if (command->infile != STDIN_FILENO)
		close(command->infile);
	if (command->outfile != STDOUT_FILENO)
		close(command->outfile);
}

void	free_command_list(t_command **command_list)
{
	t_command	*current;
	t_command	*next_command;

	current = *command_list;
	while (current != NULL)
	{
		next_command = current->next;
		free_command_argv(current);
		free_command_files(current);
		free(current);
		current = next_command;
	}
	*command_list = NULL;
}
