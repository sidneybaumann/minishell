/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/12 17:30:37 by fsan-vic          #+#    #+#             */
/*   Updated: 2024/12/19 14:10:11 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

extern void	rl_clear_history(void);

int	g_last_exit_status;

void	process_input(t_data *data)
{
	if (ft_strlen(data->user_input) > 0 && check_quotes(data) == 1)
		add_history(data->user_input);
	handle_variables(data);
}

int	validate_user_input(t_data *data)
{
	if (data->user_input == NULL)
		return (0);
	if (ft_strlen(data->user_input) == 0
		|| is_whitespace_only(data->user_input))
	{
		free(data->user_input);
		data->user_input = NULL;
		return (EXIT_SUCCESS);
	}
	return (EXIT_FAILURE);
}

int	execute_user_command(t_data *data)
{
	int	result;

	if (ft_strlen(data->user_input) > 0)
	{
		result = process_command(data);
		if (result == 1 || result == 42)
			return (1);
		else if (result > 0 && result != 1)
			return (-1);
	}
	free(data->user_input);
	data->user_input = NULL;
	return (0);
}

int	main_loop(t_data *data, struct termios *original_termios)
{
	int	handler_number;
	int	result;

	handler_number = 0;
	while (1)
	{
		handler_number = 1;
		set_signals(handler_number, original_termios);
		result = prepare_user_input(data);
		if (result == 1)
			break ;
		else if (result == 0 || result == 42)
			continue ;
		if (data->user_input == NULL)
			return (0);
		handler_number = 2;
		set_signals(handler_number, original_termios);
		result = execute_user_command(data);
		if (result == 1)
			continue ;
		else if (result == -1)
			break ;
	}
	return (g_last_exit_status);
}

int	main(int ac, char **av, char **env)
{
	t_data			data;
	struct termios	original_termios;

	g_last_exit_status = 0;
	usage(ac, av);
	initialize_data(&data, env);
	g_last_exit_status = main_loop(&data, &original_termios);
	free_data(&data);
	reset_terminal_settings(&original_termios);
	return (g_last_exit_status);
}
