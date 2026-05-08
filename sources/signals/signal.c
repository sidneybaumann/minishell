/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/16 14:07:48 by fsan-vic          #+#    #+#             */
/*   Updated: 2024/12/18 16:48:13 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	set_echoctl(int enable, struct termios *original_termios)
{
	if (original_termios == NULL)
		return ;
	if (enable)
		original_termios->c_lflag |= ECHOCTL;
	else
		original_termios->c_lflag &= ~ECHOCTL;
	tcsetattr(STDIN_FILENO, TCSANOW, original_termios);
}

void	set_signals(int handler_number, struct termios *original_termios)
{
	struct sigaction	sa;

	tcgetattr(STDIN_FILENO, original_termios);
	set_echoctl(0, original_termios);
	sigemptyset(&sa.sa_mask);
	sa.sa_handler = SIG_IGN;
	sigaction(SIGQUIT, &sa, NULL);
	if (handler_number == 1)
		sa.sa_handler = signal_handler;
	else if (handler_number == 2)
		sa.sa_handler = signal_handler_process;
	else
		return ;
	sigaction(SIGINT, &sa, NULL);
}

void	reset_terminal_settings(struct termios *original_termios)
{
	set_echoctl(1, original_termios);
	tcsetattr(STDIN_FILENO, TCSANOW, original_termios);
}

int	handle_eof(t_data *data)
{
	if (data->user_input == NULL)
	{
		g_last_exit_status = 0;
		printf("logout\n");
		return (1);
	}
	return (0);
}
