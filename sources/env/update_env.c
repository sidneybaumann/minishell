/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   update_env.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/19 15:20:27 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/18 08:58:11 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	create_env_entry(char **env_entry, const char *name, const char *value)
{
	size_t	name_len;
	size_t	value_len;

	name_len = ft_strlen(name);
	value_len = ft_strlen(value);
	*env_entry = malloc(name_len + value_len + 2);
	if (!*env_entry)
	{
		error(MALLOC_FAIL, -1);
		return ;
	}
	ft_memcpy(*env_entry, name, name_len);
	(*env_entry)[name_len] = '=';
	ft_memcpy(*env_entry + name_len + 1, value, value_len);
	(*env_entry)[name_len + value_len + 1] = '\0';
}

int	replace_existing_var(t_data *data, const char *name,
	const char *env_entry, size_t name_len)
{
	int	i;

	i = 0;
	while (data->env[i] != NULL)
	{
		if (ft_strncmp(data->env[i], name, name_len) == 0
			&& data->env[i][name_len] == '=')
		{
			free(data->env[i]);
			data->env[i] = (char *)env_entry;
			return (1);
		}
		i++;
	}
	return (0);
}

void	update_env_var(t_data *data, const char *name, const char *value)
{
	char	*env_entry;
	int		env_count;
	char	**new_env;

	create_env_entry(&env_entry, name, value);
	if (!replace_existing_var(data, name, env_entry, ft_strlen(name)))
	{
		env_count = 0;
		while (data->env[env_count] != NULL)
			env_count++;
		new_env = ft_realloc(data->env, (env_count + 2) * sizeof(char *));
		if (!new_env)
		{
			error(REALLOC_FAIL, -1);
			free((char *)env_entry);
			return ;
		}
		data->env = new_env;
		data->env[env_count] = (char *)env_entry;
		data->env[env_count + 1] = NULL;
	}
}
