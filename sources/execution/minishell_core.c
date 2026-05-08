/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell_core.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 09:23:32 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/18 09:24:47 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	**initialize_pipes(t_command *command)
{
	int	**pipes;
	int	i;

	pipes = malloc(sizeof(int *) * (command->nb_cmds - 1));
	if (!pipes)
		return (NULL);
	i = 0;
	while (i < command->nb_cmds - 1)
	{
		pipes[i] = malloc(sizeof(int) * 2);
		if (!pipes[i])
		{
			while (i-- > 0)
				free(pipes[i]);
			free(pipes);
			return (NULL);
		}
		i++;
	}
	return (pipes);
}

pid_t	*initialize_pids(t_command *command)
{
	pid_t	*pid;

	pid = malloc(sizeof(pid_t) * command->nb_cmds);
	return (pid);
}

int	free_pipes_on_error(int **pipes, int pipe_count)
{
	int	i;

	i = 0;
	while (i < pipe_count)
	{
		free(pipes[i]);
		i++;
	}
	free(pipes);
	return (error(MALLOC_FAIL, -1));
}

void	wait_for_children(pid_t *pid, int nb_cmds, int *status)
{
	int	i;

	i = 0;
	while (i < nb_cmds)
	{
		waitpid(pid[i], status, 0);
		i++;
	}
}

int	minishell(t_command *command)
{
	int		**pipes;
	pid_t	*pid;
	int		status;
	int		result;

	pipes = initialize_pipes(command);
	if (!pipes)
		return (error(MALLOC_FAIL, -1));
	pid = initialize_pids(command);
	if (!pid)
		return (free_pipes_on_error(pipes, command->nb_cmds - 1));
	create_pipe(command, 0, pipes);
	create_children(command, 0, pipes, pid);
	close_pipe(command, 0, pipes);
	wait_for_children(pid, command->nb_cmds, &status);
	result = minishell_exit(status);
	free_resources(NULL, NULL, pipes, command);
	free(pid);
	return (result);
}

// int	minishell(t_command *command)
// {
// 	int		**pipes;
// 	int		i;
// 	pid_t	*pid;
// 	int		status;
// 	int		result;

// 	i = 0;
// 	pipes = malloc(sizeof(int *) * (command->nb_cmds - 1));
// 	if (!pipes)
// 	{
// 		ultimate_free(NULL, &command, NULL);
// 		return (error(MALLOC_FAIL, -1));
// 	}
// 	while (i < command->nb_cmds - 1)
// 	{
// 		pipes[i] = malloc(sizeof(int) * 2);
// 		if (!pipes[i])
// 		{
// 			error(MALLOC_FAIL, -1);
// 			while (i-- > 0)
// 				free(pipes[i]);
// 			free(pipes);
// 			return (0);
// 		}
// 		i++;
// 	}
// 	i = 0;
// 	pid = malloc(sizeof(pid_t) * command->nb_cmds);
// 	if (!pid)
// 		return (error(MALLOC_FAIL, -1));
// 	create_pipe(command, i, pipes);
// 	create_children(command, i, pipes, pid);
// 	close_pipe(command, i, pipes);
// 	i = -1;
// 	while (++i < command->nb_cmds)
// 		waitpid(pid[i], &status, 0);
// 	result = minishell_exit(status);
// 	free_resources(NULL, NULL, pipes, command);
// 	free(pid);
// 	return (result);
// }
