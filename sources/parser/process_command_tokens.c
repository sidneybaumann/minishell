/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_command_tokens.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 11:03:50 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/18 13:43:17 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	handle_input(t_token **token, t_command *current_cmd, t_data *data)
{
	int	res;

	data->has_redirection = 1;
	res = handle_input_redirection(token, current_cmd,
			ft_strcmp((*token)->type, "INFILE") == 0);
	if (res == 42)
		return (42);
	return (0);
}

int	handle_output(t_token **token, t_command *current_cmd, t_data *data)
{
	int	res;

	data->has_redirection = 1;
	res = handle_output_redirection(token, current_cmd,
			ft_strcmp((*token)->type, "APPEND_REDIRECT") == 0);
	if (res == 42)
		return (42);
	return (0);
}

void	handle_command_arg(t_token *token, t_command *current_cmd)
{
	if (ft_strcmp(token->type, "WORD") == 0
		|| ft_strcmp(token->type, "STRING") == 0
		|| ft_strcmp(token->type, "FILE") == 0)
		add_argument_to_command(current_cmd, token->content);
}

int	process_cmd_tokens(t_token **token, t_command *current_cmd,
	t_data *data, int *cmd_assigned)
{
	int	res;

	while (*token && ft_strcmp((*token)->type, "PIPE") != 0)
	{
		assign_command_if_needed(*token, current_cmd, cmd_assigned);
		handle_command_arg(*token, current_cmd);
		if (ft_strcmp((*token)->type, "INPUT_REDIRECT") == 0
			|| ft_strcmp((*token)->type, "INFILE") == 0)
		{
			res = handle_input(token, current_cmd, data);
			if (res == 42)
				return (42);
		}
		else if (ft_strcmp((*token)->type, "OUTPUT_REDIRECT") == 0
			|| ft_strcmp((*token)->type, "APPEND_REDIRECT") == 0)
		{
			res = handle_output(token, current_cmd, data);
			if (res == 42)
				return (42);
		}
		*token = (*token)->next;
	}
	return (0);
}

// int	process_command_tokens(t_token **token, t_command *current_cmd,
// 	t_data *data, int *cmd_assigned)
// {
// 	int	res;

// 	while (*token && ft_strcmp((*token)->type, "PIPE") != 0)
// 	{
// 		assign_command_if_needed(*token, current_cmd, cmd_assigned);
// 		if (ft_strcmp((*token)->type, "WORD") == 0
// 			|| ft_strcmp((*token)->type, "STRING") == 0
// 			|| ft_strcmp((*token)->type, "FILE") == 0)
// 			add_argument_to_command(current_cmd, (*token)->content);
// 		if (ft_strcmp((*token)->type, "INPUT_REDIRECT") == 0
// 			|| ft_strcmp((*token)->type, "INFILE") == 0)
// 		{
// 			data->has_redirection = 1;
// 			res = handle_input_redirection(token, current_cmd,
// 					ft_strcmp((*token)->type, "INFILE") == 0);
// 			if (res == 42)
// 				return (42);
// 		}
// 		else if (ft_strcmp((*token)->type, "OUTPUT_REDIRECT") == 0
// 			|| ft_strcmp((*token)->type, "APPEND_REDIRECT") == 0)
// 		{
// 			data->has_redirection = 1;
// 			res = handle_output_redirection(token, current_cmd,
// 					ft_strcmp((*token)->type, "APPEND_REDIRECT") == 0);
// 			if (res == 42)
// 				return (42);
// 		}
// 		*token = (*token)->next;
// 	}
// 	return (0);
// }