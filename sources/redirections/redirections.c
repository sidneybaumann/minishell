/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/17 14:34:53 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/12 18:33:08 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	manage_input(int index, int **pipes, t_command *command)
{
	if (index > 0 && command->infile == STDIN_FILENO)
	{
		if (dup2(pipes[index - 1][0], STDIN_FILENO) == -1)
		{
			perror("Error in dup2 for reading from pipe");
			exit(EXIT_FAILURE);
		}
	}
	else if (command->infile != STDIN_FILENO)
	{
		if (dup2(command->infile, STDIN_FILENO) == -1)
		{
			perror("Error in dup2 for infile");
			exit(EXIT_FAILURE);
		}
		if (command->infile > 2)
			close(command->infile);
	}
}

void	manage_output(int index, int **pipes, int num_cmds, t_command *command)
{
	if (index < num_cmds - 1 && command->outfile == STDOUT_FILENO)
	{
		if (dup2(pipes[index][1], STDOUT_FILENO) == -1)
		{
			perror("Error in dup2 for writing to pipe");
			exit(EXIT_FAILURE);
		}
	}
	else if (command->outfile != STDOUT_FILENO)
	{
		if (dup2(command->outfile, STDOUT_FILENO) == -1)
		{
			perror("Error in dup2 for outfile");
			exit(EXIT_FAILURE);
		}
		if (command->outfile > 2)
			close(command->outfile);
	}
}

// void	add_redirection_order(t_command *command, const char *type)
// {
// 	int	count;

// 	count = 0;
// 	while (command->ordered_redirections
// 		&& command->ordered_redirections[count].type != NULL)
// 		count++;
// 	command->ordered_redirections = ft_realloc(command->ordered_redirections,
// 			sizeof(t_redirection_order) * (count + 2));
// 	if (!command->ordered_redirections)
// 		exit(EXIT_FAILURE);
// 	command->ordered_redirections[count].type = ft_strdup(type);
// 	command->ordered_redirections[count].index = count;
// 	command->ordered_redirections[count + 1].type = NULL;
// }
