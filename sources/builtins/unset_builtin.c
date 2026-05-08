/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset_builtin.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/17 14:34:03 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/18 16:48:13 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	remove_from_env(char **env, const char *name)
{
	size_t	name_len;
	int		i;
	int		j;

	name_len = ft_strlen(name);
	i = 0;
	while (env[i] != NULL)
	{
		if (ft_strncmp(env[i], name, name_len) == 0 && env[i][name_len] == '=')
		{
			free(env[i]);
			j = i;
			while (env[j] != NULL)
			{
				env[j] = env[j + 1];
				j++;
			}
			break ;
		}
		i++;
	}
}

void	remove_from_exported_vars(char **exported_vars, const char *name)
{
	int		i;
	int		j;

	i = 0;
	while (exported_vars[i] != NULL)
	{
		if (ft_strcmp(exported_vars[i], name) == 0)
		{
			free(exported_vars[i]);
			j = i;
			while (exported_vars[j] != NULL)
			{
				exported_vars[j] = exported_vars[j + 1];
				j++;
			}
			break ;
		}
		i++;
	}
}

void	unset_builtin(t_data *data, const char *name)
{
	g_last_exit_status = 0;
	remove_from_env(data->env, name);
	if (data->exported_vars)
		remove_from_exported_vars(data->exported_vars, name);
}
