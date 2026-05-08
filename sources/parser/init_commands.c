/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_commands.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/19 18:36:19 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/18 11:08:51 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

char	**initialize_argv(int size, t_command *cmd)
{
	char	**argv;

	argv = ft_calloc(size, sizeof(char *));
	if (!argv)
	{
		error("Minishell : calloc failed", -1);
		free(cmd);
		return (NULL);
	}
	return (argv);
}

t_command	*allocate_command_struct(void)
{
	t_command	*cmd;

	cmd = malloc(sizeof(t_command));
	if (!cmd)
		error(MALLOC_FAIL, -1);
	return (cmd);
}

int	initialize_command_fields(t_command *cmd,
	int cmd_id, t_data *data, t_token *head)
{
	cmd->cmd_id = cmd_id;
	cmd->nb_cmds = 0;
	cmd->argv = initialize_argv(BUFSIZ, cmd);
	if (!cmd->argv)
	{
		error(CALLOC_FAIL, -1);
		free_command_list(&cmd);
		return (0);
	}
	if (!head || !head->content)
	{
		error("Invalid token content in head", -1);
		free_command_list(&cmd);
		return (0);
	}
	cmd->argv[0] = ft_strdup(head->content);
	if (!cmd->argv[0])
	{
		error(STRDUP_FAIL, -1);
		free(cmd->argv);
		free_command_list(&cmd);
		return (0);
	}
	cmd->data = data;
	return (1);
}

int	initialize_command_io(t_command *cmd, t_token *head)
{
	(void)head;
	cmd->infile = STDIN_FILENO;
	cmd->outfile = STDOUT_FILENO;
	cmd->is_pipe = 0;
	cmd->prev = NULL;
	cmd->next = NULL;
	return (1);
}

t_command	*initialize_command(int cmd_id, t_data *data, t_token *head)
{
	t_command	*cmd;

	cmd = allocate_command_struct();
	if (!cmd)
		return (NULL);
	if (!initialize_command_fields(cmd, cmd_id, data, head))
		return (NULL);
	if (!initialize_command_io(cmd, head))
	{
		free_command_list(&cmd);
		return (NULL);
	}
	return (cmd);
}

// t_command	*initialize_command(int cmd_id, t_data *data, t_token *head)
// {
// 	t_command	*cmd;

// 	cmd = malloc(sizeof(t_command));
// 	if (!cmd)
// 	{
// 		error(MALLOC_FAIL, -1);
// 		return (NULL);
// 	}
// 	cmd->cmd_id = cmd_id;
// 	cmd->nb_cmds = 0;
// 	cmd->argv = initialize_argv(BUFSIZ, cmd);
// 	if (!cmd->argv)
// 	{
// 		error(CALLOC_FAIL, -1);
// 		free_command_list(&cmd);
// 		return (NULL);
// 	}
// 	if (!head || !head->content)
// 	{
// 		error("Invalid token content in head", -1);
// 		free_command_list(&cmd);
// 		return (NULL);
// 	}
// 	cmd->argv[0] = ft_strdup(head->content);
// 	if (!cmd->argv[0])
// 	{
// 		error(STRDUP_FAIL, -1);
// 		free(cmd->argv);
// 		free_command_list(&cmd);
// 		return (NULL);
// 	}
// 	cmd->infile = STDIN_FILENO;
// 	cmd->outfile = STDOUT_FILENO;
// 	cmd->is_pipe = 0;
// 	cmd->prev = NULL;
// 	cmd->next = NULL;
// 	cmd->data = data;
// 	return (cmd);
// }
