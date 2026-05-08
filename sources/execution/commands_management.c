/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   commands_management.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/17 14:34:35 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/16 16:01:11 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	execute_cd(t_data *data, t_command *command)
{
	if (command->argv[1])
		cd_builtin(data, command->argv[1]);
	else
		cd_builtin(data, NULL);
}

void	execute_export(t_data *data, t_command *command)
{
	int	i;

	i = 1;
	if (!command->argv[i])
		export_builtin(data, NULL);
	else
	{
		while (command->argv[i])
		{
			export_builtin(data, command->argv[i]);
			i++;
		}
	}
}

void	execute_unset(t_data *data, t_command *command)
{
	int	i;

	i = 1;
	if (!command->argv[i])
		unset_builtin(data, "");
	else
	{
		while (command->argv[i])
		{
			unset_builtin(data, command->argv[i]);
			i++;
		}
	}
}

int	execute_builtin_commands(t_data *data, t_command *command)
{
	if (!data || !command)
		return (0);
	if (ft_strcmp(command->argv[0], "pwd") == 0)
		pwd_builtin();
	else if (ft_strcmp(command->argv[0], "cd") == 0)
		execute_cd(data, command);
	else if (ft_strcmp(command->argv[0], "export") == 0)
		execute_export(data, command);
	else if (ft_strcmp(command->argv[0], "unset") == 0)
		execute_unset(data, command);
	else if (ft_strcmp(command->argv[0], "env") == 0)
		env_builtin(data);
	else if (ft_strcmp(command->argv[0], "echo") == 0)
		echo_builtin(command);
	else if (ft_strcmp(command->argv[0], "exit") == 0)
		exit_builtin(command);
	else
		return (1);
	return (0);
}

void	update_cmd_list(t_data *data, t_command *command_list)
{
	t_command	*current;
	int			nb_cmds;

	data->cmd = command_list;
	if (!command_list)
		return ;
	nb_cmds = get_number_of_commands(command_list);
	current = command_list;
	while (current)
	{
		current->nb_cmds = nb_cmds;
		current = current->next;
	}
}
