/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/17 14:35:23 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/18 13:50:28 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	handle_command_argument(t_token *head, t_command *current_cmd)
{
	int	i;

	if (current_cmd == NULL)
	{
		printf("bash: %s: No such file or directory\n", head->content);
		return ;
	}
	i = 1;
	while (current_cmd->argv[i] != NULL)
		i++;
	if (current_cmd->argv[i])
		free(current_cmd->argv[i]);
	current_cmd->argv[i] = ft_strdup(head->content);
	if (!current_cmd->argv[i])
	{
		error(STRDUP_FAIL, -1);
		return ;
	}
}

void	process_pipe(t_token **token, t_command **current_cmd,
	t_data *data, int *cmd_assigned)
{
	if (*token && ft_strcmp((*token)->type, "PIPE") == 0)
	{
		data->has_pipe = 1;
		handle_pipe(*current_cmd);
		*token = (*token)->next;
		*current_cmd = NULL;
		*cmd_assigned = 0;
	}
}

void	assign_command_if_needed(t_token *token, t_command *current_cmd,
	int *cmd_assigned)
{
	if ((ft_strcmp(token->type, "COMMAND") == 0
			|| ft_strcmp(token->type, "BUILTIN") == 0) && !*cmd_assigned)
	{
		if (current_cmd->argv[0]
			&& ft_strcmp(current_cmd->argv[0], "none") == 0)
		{
			if (current_cmd->argv[0])
				free(current_cmd->argv[0]);
			current_cmd->argv[0] = ft_strdup(token->content);
			if (!current_cmd->argv[0])
			{
				free_command_list(&current_cmd);
				error(STRDUP_FAIL, -1);
				return ;
			}
			*cmd_assigned = 1;
		}
	}
}

int	parse_tokens_into_commands(t_token *head,
	t_command **cmd_list, t_data *data)
{
	t_command	*crt_cmd;
	int			cmd_id;
	t_token		*token;
	int			cmd_set;

	crt_cmd = NULL;
	cmd_id = 1;
	token = head;
	cmd_set = 0;
	while (token)
	{
		check_redirection_and_pipe_flags(&token, data);
		if (!crt_cmd || ft_strcmp(crt_cmd->argv[0], "none") == 0)
		{
			crt_cmd = init_new_command(&cmd_id, data, cmd_list);
			if (!crt_cmd)
				return (free_command_list(&crt_cmd), -1);
		}
		if (process_cmd_tokens(&token, crt_cmd, data, &cmd_set) == 42)
			return (ultimate_free(NULL, cmd_list, NULL), 42);
		if (validate_command(crt_cmd) == 1)
			return (1);
		process_pipe(&token, &crt_cmd, data, &cmd_set);
	}
	return (0);
}

// int	parse_tokens_into_commands(t_token *head,
// 	t_command **command_list, t_data *data)
// {
// 	t_command	*current_cmd;
// 	int			cmd_id;
// 	t_token		*token;
// 	int			cmd_assigned;

// 	current_cmd = NULL;
// 	cmd_id = 1;
// 	token = head;
// 	cmd_assigned = 0;
// 	while (token)
// 	{
// 		check_redirection_and_pipe_flags(&token, data);
// 		if (!current_cmd || ft_strcmp(current_cmd->argv[0], "none") == 0)
// 		{
// 			current_cmd = init_new_command(&cmd_id, data, command_list);
// 			if (!current_cmd)
// 			{
// 				free_command_list(&current_cmd);
// 				error(MALLOC_FAIL, -1);
// 				return (-1);
// 			}
// 		}
// 		if (process_command_tokens(&token,
// 				current_cmd, data, &cmd_assigned) == 42)
// 		{
// 			ultimate_free(NULL, command_list, &head);
// 			return (42);
// 		}
// 		if (validate_command(current_cmd) == 1)
// 			return (1);
// 		process_pipe(&token, &current_cmd, data, &cmd_assigned);
// 	}
// 	return (0);
// }
