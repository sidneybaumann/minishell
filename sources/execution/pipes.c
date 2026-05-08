/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipes.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/17 14:19:21 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/18 09:26:39 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	create_pipe(t_command *command, int i, int **pipes)
{
	while (i < command->nb_cmds - 1)
	{
		if (pipe(pipes[i]) == -1)
			error(PIPE_ERR, 1);
		i++;
	}
}

void	create_children(t_command *command, int i, int **pipes, pid_t *pid)
{
	t_command	*current_command;

	i = 0;
	current_command = command;
	while (i < command->nb_cmds && current_command)
	{
		pid[i] = fork();
		if (pid[i] == -1)
			error(PIPE_ERR, 1);
		if (pid[i] == 0)
		{
			child_process(i, current_command, pipes);
			exit(0);
		}
		current_command = current_command->next;
		i++;
	}
}

void	close_pipe(t_command *command, int i, int **pipes)
{
	i = 0;
	while (i < command->nb_cmds - 1)
	{
		close(pipes[i][0]);
		close(pipes[i][1]);
		i++;
	}
}

void	handle_pipe(t_command *current_command)
{
	if (current_command)
		current_command->is_pipe = 1;
}

void	handle_pipes(int index, int **pipes, int num_cmds, t_command *command)
{
	int	j;

	if (index > 0 && command->infile == STDIN_FILENO)
	{
		if (dup2(pipes[index - 1][0], STDIN_FILENO) == -1)
			error_exit("Error in dup2 for reading from pipe", EXIT_FAILURE);
	}
	if (index < num_cmds - 1 && command->outfile == STDOUT_FILENO)
	{
		if (dup2(pipes[index][1], STDOUT_FILENO) == -1)
			error_exit("Error in dup2 for writing to pipe", EXIT_FAILURE);
	}
	j = 0;
	while (j < num_cmds - 1)
	{
		if (j != index - 1)
			close(pipes[j][0]);
		if (j != index)
			close(pipes[j][1]);
		j++;
	}
}
