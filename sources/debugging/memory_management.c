/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   memory_management.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/19 17:12:54 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/18 08:57:17 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	free_resources(char **cmd, char *path, int **pipes, t_command *data)
{
	int	i;

	i = 0;
	if (path != NULL)
		free(path);
	if (cmd != NULL)
	{
		while (cmd[i] != NULL)
		{
			free(cmd[i]);
			cmd[i] = NULL;
			i++;
		}
		free(cmd);
	}
	i = 0;
	if (pipes != NULL)
	{
		while (i < data->nb_cmds - 1)
		{
			free(pipes[i]);
			i++;
		}
		free(pipes);
	}
}

// void	free_command_list(t_command **command_list)
// {
// 	t_command	*current;
// 	t_command	*next_command;
// 	int			i;

// 	current = *command_list;
// 	while (current != NULL)
// 	{
// 		next_command = current->next;
// 		if (current->argv)
// 		{
// 			i = 0;
// 			while (current->argv[i] != NULL)
// 			{
// 				free(current->argv[i]);
// 				i++;
// 			}
// 			free(current->argv);
// 		}
// 		if (current->infile != STDIN_FILENO)
// 			close(current->infile);
// 		if (current->outfile != STDOUT_FILENO)
// 			close(current->outfile);
// 		free(current);
// 		current = next_command;
// 	}
// 	*command_list = NULL;
// }

void	free_tokens(t_token **head)
{
	t_token	*current;
	t_token	*next_node;

	if (head == NULL || *head == NULL)
		return ;
	current = *head;
	while (current != NULL)
	{
		next_node = current->next;
		free(current->content);
		free(current->type);
		free(current);
		current = next_node;
	}
	*head = NULL;
}

void	free_data(t_data *data)
{
	if (data == NULL)
		return ;
	free_user_input(data);
	free_env(data);
	free_exported_vars(data);
	free_paths(data);
	free_additional_fields(data);
	if (data->token != NULL)
		free_tokens(&data->token);
	if (data->cmd != NULL)
		free_command_list(&data->cmd);
}

// void	free_data(t_data *data)
// {
// 	int	i;

// 	if (data == NULL)
// 		return ;
// 	if (data->user_input)
// 		free(data->user_input);
// 	if (data->more_input)
// 		free(data->more_input);
// 	if (data->env)
// 	{
// 		i = 0;
// 		while (data->env[i] != NULL)
// 		{
// 			free(data->env[i]);
// 			i++;
// 		}
// 		free(data->env);
// 	}
// 	if (data->exported_vars)
// 	{
// 		i = 0;
// 		while (data->exported_vars[i] != NULL)
// 		{
// 			free(data->exported_vars[i]);
// 			i++;
// 		}
// 		free(data->exported_vars);
// 	}
// 	if (data->pwd)
// 		free(data->pwd);
// 	if (data->oldpwd)
// 		free(data->oldpwd);
// 	if (data->last_arg)
// 		free(data->last_arg);
// 	if (data->token != NULL)
// 		free_tokens(&data->token);
// 	if (data->cmd != NULL)
// 		free_command_list(&data->cmd);
// }

void	ultimate_free(t_data *data, t_command **command_list,
	t_token **token_list)
{
	if (data)
		free_data(data);
	if (token_list)
		free_tokens(token_list);
	if (command_list)
		free_command_list(command_list);
}
