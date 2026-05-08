/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_functions2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 11:27:41 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/18 11:32:54 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

char	*get_path(char *cmd, t_data *data)
{
	char	**paths;
	char	*path;
	char	*part_path;
	int		i;

	i = 0;
	while (data->env[i] && ft_strnstr(data->env[i], "PATH=", 5) == NULL)
		i++;
	if (!data->env[i] || data->env[i][5] == '\0')
		return (NULL);
	paths = ft_split(data->env[i] + 5, ':');
	i = 0;
	while (paths && paths[i])
	{
		part_path = ft_strjoin(paths[i], "/");
		path = ft_strjoin(part_path, cmd);
		free_resources(NULL, part_path, NULL, NULL);
		if (access(path, F_OK | X_OK) == 0)
			return (free_resources(paths, NULL, NULL, NULL), path);
		free_resources(NULL, path, NULL, NULL);
		i++;
	}
	free_resources(paths, NULL, NULL, NULL);
	return (NULL);
}

void	get_env_variable_name(char **ptr, char *var_name)
{
	size_t	i;

	i = 0;
	if (**ptr == '$')
		(*ptr)++;
	while (ft_isalnum(**ptr) || **ptr == '_')
	{
		if (i < sizeof(var_name) - 1)
			var_name[i++] = **ptr;
		(*ptr)++;
	}
	var_name[i] = '\0';
}
