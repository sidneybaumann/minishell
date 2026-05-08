/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   multiline_input.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/19 19:13:01 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/18 16:48:13 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	handle_multiline(t_data *data)
{
	if (check_quotes(data) != 1)
	{
		if (read_continued_input(data) == 42)
		{
			free(data->user_input);
			data->user_input = NULL;
			return (42);
		}
	}
	return (0);
}

int	handle_eof_condition(t_data *data, char *new_input)
{
	if (new_input != NULL)
		return (0);
	if (!check_quotes(data))
	{
		printf("\033[1A");
		printf("\033[2C");
		printf(UNEXPECTED_EOF);
		printf(EOF_INTERRUPT);
		g_last_exit_status = 258;
		return (42);
	}
	free(data->user_input);
	data->user_input = NULL;
	return (0);
}

size_t	append_user_input(t_data *data, char *new_input, size_t total_length)
{
	char	*temp;
	size_t	new_input_len;

	new_input_len = ft_strlen(new_input);
	total_length += new_input_len + 1;
	temp = ft_realloc(data->user_input, total_length + 1);
	if (!temp)
	{
		free(new_input);
		free(data->user_input);
		return (error(MALLOC_FAIL, -1));
	}
	data->user_input = temp;
	if (ft_strlen(data->user_input) > 0)
		ft_strlcat(data->user_input, "\n", total_length + 1);
	ft_strlcat(data->user_input, new_input, total_length + 1);
	return (total_length);
}

int	read_continued_input(t_data *data)
{
	char	*new_input;
	size_t	total_length;

	if (data->user_input)
		total_length = ft_strlen(data->user_input);
	while (1)
	{
		new_input = readline("> ");
		if (handle_eof_condition(data, new_input) == 42)
			return (42);
		total_length = append_user_input(data, new_input, total_length);
		free(new_input);
		if (check_quotes(data))
		{
			add_history(data->user_input);
			handle_variables(data);
			break ;
		}
	}
	return (0);
}
