/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   commands_external.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/17 14:34:35 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/18 16:48:13 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	execute_command_list(t_data *data, t_command *command_list)
{
	t_command	*cmd;

	if (!command_list)
		return ;
	cmd = command_list;
	while (cmd)
	{
		if (!cmd->argv || !cmd->argv[0])
		{
			printf("Error: Invalid command arguments in pipeline.\n");
			g_last_exit_status = 127;
			return ;
		}
		cmd = cmd->next;
	}
	cmd = command_list;
	if (data->has_redirection || data->has_pipe || !is_builtin(cmd->argv[0]))
	{
		g_last_exit_status = minishell(cmd);
		if (g_last_exit_status == -1)
			printf("Error: Failed to execute minishell.\n");
	}
	else
		g_last_exit_status = execute_builtin_commands(cmd->data, cmd);
}

int	minishell_execve(t_command *command)
{
	char	*path;

	if (!command || !command->argv || !command->argv[0])
		error("Error: Invalid command or arguments\n", EXIT_FAILURE);
	path = get_path(command->argv[0], command->data);
	if (!path)
	{
		if (access(command->argv[0], F_OK | X_OK) == 0)
		{
			g_last_exit_status = (execve(command->argv[0], command->argv,
						command->data->env));
			return (g_last_exit_status);
		}
		else
		{
			g_last_exit_status = handle_nonexistent_commands(command);
			return (g_last_exit_status);
		}
	}
	execve(path, command->argv, command->data->env);
	printf(NO_CMD);
	free_resources(command->argv, path, NULL, NULL);
	g_last_exit_status = EXIT_FAILURE;
	return (EXIT_FAILURE);
}

int	handle_nonexistent_commands(t_command *command)
{
	char	*error_msg;
	char	*temp;

	temp = ft_strjoin("bash: ", command->argv[0]);
	if (!temp)
		return (127);
	if (ft_strchr(command->argv[0], '/') == NULL)
		error_msg = ft_strjoin(temp, ": command not found\n");
	else
		error_msg = ft_strjoin(temp, ": no such file or directory\n");
	free(temp);
	if (!error_msg)
		return (127);
	error(error_msg, 127);
	free(error_msg);
	return (127);
}

// int	handle_nonexistent_commands(t_command *command)
// {
// 	char	*error_msg;

// 	if (ft_strchr(command->argv[0], '/') == NULL)
// 	{
// 		error_msg = ft_strjoin("bash: ", command->argv[0]);
// 		error_msg = ft_strjoin(error_msg, ": command not found\n");
// 		error(error_msg, 127);
// 		free(error_msg);
// 		return (127);
// 	}
// 	else
// 	{
// 		error_msg = ft_strjoin("bash: ", command->argv[0]);
// 		error_msg = ft_strjoin(error_msg, ": no such file or directory\n");
// 		error(error_msg, 127);
// 		free(error_msg);
// 		return (127);
// 	}
// }
