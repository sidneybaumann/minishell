/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environment.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/08 17:51:54 by fsan-vic          #+#    #+#             */
/*   Updated: 2024/12/13 11:54:29 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

char	*extract_variable_name(const char *arg)
{
	char	*equal_sign;
	size_t	name_len;
	char	*name;

	equal_sign = ft_strchr(arg, '=');
	if (!equal_sign)
		return (NULL);
	name_len = equal_sign - arg;
	name = malloc(name_len + 1);
	if (!name)
	{
		error(MALLOC_FAIL, -1);
		return (NULL);
	}
	ft_memcpy(name, arg, name_len);
	name[name_len] = '\0';
	return (name);
}

void	remove_existing_variable(t_data *data, const char *name)
{
	int	i;

	i = 0;
	while (data->exported_vars && data->exported_vars[i])
	{
		if (ft_strcmp(data->exported_vars[i], name) == 0)
		{
			free(data->exported_vars[i]);
			while (data->exported_vars[i + 1])
			{
				data->exported_vars[i] = data->exported_vars[i + 1];
				i++;
			}
			data->exported_vars[i] = NULL;
			break ;
		}
		i++;
	}
}

void	update_env_variable(t_data *data, const char *arg)
{
	char	*name;

	name = extract_variable_name(arg);
	if (!name)
		return ;
	remove_existing_variable(data, name);
	update_env_var(data, name, ft_strchr(arg, '=') + 1);
	free(name);
}
