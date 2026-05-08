/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_functions.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 08:41:26 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/18 08:48:36 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	free_user_input(t_data *data)
{
	if (data->user_input)
		free(data->user_input);
	if (data->more_input)
		free(data->more_input);
}

void	free_env(t_data *data)
{
	int	i;

	if (data->env)
	{
		i = 0;
		while (data->env[i] != NULL)
		{
			free(data->env[i]);
			i++;
		}
		free(data->env);
	}
}

void	free_exported_vars(t_data *data)
{
	int	i;

	if (data->exported_vars)
	{
		i = 0;
		while (data->exported_vars[i] != NULL)
		{
			free(data->exported_vars[i]);
			i++;
		}
		free(data->exported_vars);
	}
}

void	free_paths(t_data *data)
{
	if (data->pwd)
		free(data->pwd);
	if (data->oldpwd)
		free(data->oldpwd);
}

void	free_additional_fields(t_data *data)
{
	if (data->last_arg)
		free(data->last_arg);
}
