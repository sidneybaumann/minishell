/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_management.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/17 14:34:22 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/18 16:48:13 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

extern void	rl_clear_history(void);

int	error(char *text, int code)
{
	if (text == NULL)
		perror(NULL);
	else
		ft_putstr_fd(text, 2);
	g_last_exit_status = code;
	return (code);
}

void	error_exit(char *text, int code)
{
	if (text == NULL)
		perror(NULL);
	else
		ft_putstr_fd(text, 2);
	exit(code);
}

void	check_open_fail(void)
{
	if (errno == EACCES)
		error(NO_PERM, 1);
	else if (errno == ENOENT)
		error(NO_FILE, 127);
	else if (errno == ENOSPC)
		error(MEM_ERR, 1);
	else
		error(OPEN_FAIL, 1);
}

void	cleanup(t_data *data)
{
	int	i;

	i = 0;
	if (data->pwd)
		free(data->pwd);
	if (data->oldpwd)
		free(data->oldpwd);
	if (data->last_arg)
		free(data->last_arg);
	while (data->env[i] != NULL)
	{
		free(data->env[i]);
		i++;
	}
	free(data->env);
	rl_clear_history();
}
