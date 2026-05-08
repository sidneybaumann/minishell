/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo_builtin.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/17 14:33:36 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/18 16:48:13 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	echo_builtin(t_command *command)
{
	int	new_line;
	int	i;

	new_line = 1;
	i = 1;
	g_last_exit_status = 0;
	if (!command->argv[1])
	{
		printf("\n");
		return ;
	}
	if (ft_strcmp(command->argv[1], "-n") == 0)
	{
		new_line = 0;
		i = 2;
	}
	while (command->argv[i])
	{
		printf("%s", command->argv[i]);
		if (command->argv[i + 1])
			printf(" ");
		i++;
	}
	if (new_line)
		printf("\n");
}
