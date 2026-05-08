/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_command.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 09:40:01 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/18 13:45:02 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	handle_tokenization(t_data *data, t_token **head)
{
	int	res;

	replace_dev_random_in_user_input(&data->user_input);
	res = tokenize_input(data->user_input, head, data);
	if (res == 42)
		return (42);
	else if (res == 69)
		return (1);
	if (!*head)
	{
		free(data->user_input);
		data->user_input = NULL;
		return (1);
	}
	data->token = *head;
	return (0);
}

int	handle_parsing(t_token *head, t_command **command_list, t_data *data)
{
	int	res;

	res = parse_tokens_into_commands(head, command_list, data);
	if (res == 1 || res == 42)
		return (1);
	update_cmd_list(data, *command_list);
	update_last_argument_and_env(data);
	return (0);
}

void	handle_execution(t_data *data, t_command *command_list)
{
	execute_command_list(data, command_list);
}

int	process_command(t_data *data)
{
	t_token		*head;
	t_command	*command_list;
	int			res;

	head = NULL;
	command_list = NULL;
	data->has_redirection = 0;
	data->has_pipe = 0;
	if (data->user_input)
	{
		res = handle_tokenization(data, &head);
		if (res != 0)
			return (res);
		res = handle_parsing(head, &command_list, data);
		if (res != 0)
			return (res);
		handle_execution(data, command_list);
	}
	ultimate_free(NULL, &command_list, &data->token);
	data->cmd = NULL;
	return (0);
}

// int	process_command(t_data *data)
// {
// 	t_token		*head;
// 	t_command	*command_list;
// 	int			res;

// 	head = NULL;
// 	command_list = NULL;
// 	data->has_redirection = 0;
// 	data->has_pipe = 0;
// 	if (data->user_input)
// 	{
// 		replace_dev_random_in_user_input(&data->user_input);
// 		res = tokenize_input(data->user_input, &head, data);
// 		if (res == 42)
// 		{
// 			return (42);
// 		}
// 		else if (res == (69))
// 		{
// 			return (1);
// 		}
// 		if (!head)
// 		{
// 			free(data->user_input);
// 			data->user_input = NULL;
// 			return (1);
// 		}
// 		data->token = head;
// 		res = parse_tokens_into_commands(head, &command_list, data);
// 		if (res == 1)
// 			return (1);
// 		else if (res == 42)
// 			return (1);
// 		update_cmd_list(data, command_list);
// 		update_last_argument_and_env(data);
// 	}
// 	execute_command_list(data, command_list);
// 	ultimate_free(NULL, &command_list, &data->token);
// 	data->cmd = NULL;
// 	return (0);
// }
