/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child_process.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/17 14:34:35 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/18 16:48:13 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	child_process(int i, t_command *command, int **pipes)
{
	manage_input(i, pipes, command);
	manage_output(i, pipes, command->nb_cmds, command);
	handle_pipes(i, pipes, command->nb_cmds, command);
	if (is_builtin(command->argv[0]))
	{
		execute_builtin_commands(command->data, command);
		exit(0);
	}
	else
		minishell_execve(command);
	exit(g_last_exit_status);
}

void	handle_quotes_and_vars_new(t_data *data)
{
	size_t	result_size;
	char	*copy;
	char	*result;

	copy = ft_strdup(data->more_input);
	if (!copy)
	{
		free_resources(NULL, data->more_input, NULL, NULL);
		error(STRDUP_FAIL, -1);
		return ;
	}
	result = allocate_result_buffer(copy, &result_size);
	process_input_with_ctx(data, &copy, &result, &result_size);
	free(data->more_input);
	data->more_input = result;
	free(copy);
	copy = NULL;
}
