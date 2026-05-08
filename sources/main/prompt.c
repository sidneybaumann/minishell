/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prompt.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 10:51:33 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/18 12:17:23 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	prompt(t_data *data)
{
	const char	*user;
	char		prompt[300];
	char		cwd[200];

	user = my_getenv(data, "USER");
	if (!user)
		user = "42-student";
	prompt[0] = '\0';
	ft_strlcat(prompt, "\001\033[1;32m\002minishell:\001\033[0m\002",
		sizeof(prompt));
	if (getcwd(cwd, sizeof(cwd)) != NULL)
		my_getcwd(data, prompt, cwd);
	if (user)
	{
		ft_strlcat(prompt, " ", sizeof(prompt));
		ft_strlcat(prompt, user, sizeof(prompt));
	}
	ft_strlcat(prompt, "$ ", sizeof(prompt));
	data->user_input = readline(prompt);
}

int	prepare_user_input(t_data *data)
{
	prompt(data);
	if (handle_eof(data) == 1)
		return (1);
	if (validate_user_input(data) == 0)
		return (0);
	process_input(data);
	if (handle_multiline(data) == 42)
		return (42);
	return (-1);
}
