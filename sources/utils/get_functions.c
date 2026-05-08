/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_functions.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/29 11:28:31 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/18 11:40:37 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	free_new_env(char **new_env, int count)
{
	while (--count >= 0)
		free(new_env[count]);
	free(new_env);
}

char	**duplicate_env(char **env, int count)
{
	char	**new_env;
	int		i;

	new_env = malloc((count + 1) * sizeof(char *));
	if (!new_env)
		return (NULL);
	i = 0;
	while (i < count)
	{
		new_env[i] = ft_strdup(env[i]);
		if (!new_env[i])
		{
			free_new_env(new_env, i);
			return (NULL);
		}
		i++;
	}
	new_env[count] = NULL;
	return (new_env);
}

char	**get_env(char **env)
{
	int		count;
	char	**new_env;

	count = 0;
	while (env[count] != NULL)
		count++;
	new_env = duplicate_env(env, count);
	if (!new_env)
	{
		free_resources(env, NULL, NULL, NULL);
		error(MALLOC_FAIL, -1);
		return (NULL);
	}
	return (new_env);
}

// char	**get_env(char **env)
// {
// 	int		count;
// 	int		i;
// 	char	**new_env;

// 	count = 0;
// 	i = 0;
// 	while (env[count] != NULL)
// 		count++;
// 	new_env = malloc((count + 1) * sizeof(char *));
// 	if (!new_env)
// 	{
// 		free_resources(env, NULL, NULL, NULL);
// 		error(MALLOC_FAIL, -1);
// 		return (NULL);
// 	}
// 	while (i < count)
// 	{
// 		new_env[i] = ft_strdup(env[i]);
// 		if (!new_env[i])
// 		{
// 			error("Duplication failed\n", -1);
// 			free_new_env(new_env, i);
// 			return (NULL);
// 		}
// 		i++;
// 	}
// 	new_env[count] = NULL;
// 	return (new_env);
// }

char	*my_getenv(t_data *data, const char *name)
{
	size_t	name_len;
	int		i;

	name_len = ft_strlen(name);
	i = 0;
	while (data->env[i] != NULL)
	{
		if (ft_strncmp(data->env[i], name, name_len) == 0
			&& data->env[i][name_len] == '=')
			return (data->env[i] + name_len + 1);
		i++;
	}
	return (NULL);
}

void	my_getcwd(t_data *data, char *prompt, char *cwd)
{
	const char	*home;
	char		*last_dir;

	home = my_getenv(data, "HOME");
	if (home && ft_strcmp(cwd, home) == 0)
		ft_strlcat(prompt, "~", 300);
	else
	{
		last_dir = ft_strrchr(cwd, '/');
		if (last_dir && *(last_dir + 1) != '\0')
			last_dir++;
		else
			last_dir = cwd;
		ft_strlcat(prompt, last_dir, 300);
	}
}
