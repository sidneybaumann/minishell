/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   more_input.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 09:02:53 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/18 15:21:54 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

// int	prompt_for_more_input(t_token **token_list, t_data *data)
// {
// 	t_token		*new_tokens;
// 	char		*new_input;

// 	if (is_pipeline_incomplete(*token_list))
// 	{
// 		while (1)
// 		{
// 			new_input = readline("> ");
// 			if (new_input == NULL)
// 				return (42);
// 			if (new_input && *new_input)
// 			{
// 				new_tokens = NULL;
// 				data->more_input = ft_strdup(new_input);
// 				if (!data->more_input)
// 				{
// 					error(STRDUP_FAIL, -1);
// 					return (-1);
// 				}
// 				free(new_input);
// 				handle_quotes_and_vars_new(data);
// 				tokenize_input(data->more_input, &new_tokens, data);
// 				append_tokens_to_list(token_list, new_tokens);
// 				free(data->more_input);
// 				data->more_input = NULL;
// 				update_type(*token_list);
// 				break ;
// 			}
// 			else
// 				free(new_input);
// 		}
// 	}
// 	return (0);
// }

int	process_new_input(t_token **token_list, t_data *data, char *new_input)
{
	t_token	*new_tokens;

	data->more_input = ft_strdup(new_input);
	if (!data->more_input)
	{
		error(STRDUP_FAIL, -1);
		free(new_input);
		return (-1);
	}
	free(new_input);
	handle_quotes_and_vars_new(data);
	new_tokens = NULL;
	tokenize_input(data->more_input, &new_tokens, data);
	append_tokens_to_list(token_list, new_tokens);
	free(data->more_input);
	data->more_input = NULL;
	update_type(*token_list);
	return (0);
}

int	handle_incomplete_pipeline(t_token **token_list, t_data *data)
{
	char	*new_input;

	while (1)
	{
		new_input = readline("> ");
		if (new_input == NULL)
			return (42);
		if (new_input && *new_input)
		{
			if (process_new_input(token_list, data, new_input) == -1)
				return (-1);
			break ;
		}
		free(new_input);
	}
	return (0);
}

int	prompt_for_more_input(t_token **token_list, t_data *data)
{
	if (is_pipeline_incomplete(*token_list))
	{
		if (handle_incomplete_pipeline(token_list, data) == 42)
			return (42);
	}
	return (0);
}
