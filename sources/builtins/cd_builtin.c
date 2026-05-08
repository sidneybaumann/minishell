/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_builtin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/12 10:55:34 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/19 13:43:09 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

const char	*handle_cd_home(t_data *data, const char *path)
{
	const char	*home_env;

	home_env = my_getenv(data, "HOME");
	if (home_env == NULL)
		printf("cd: HOME not set\n");
	if (path == NULL || ft_strcmp(path, "") == 0 || ft_strcmp(path, "~") == 0)
		return (home_env);
	return (path);
}

const char	*handle_cd_oldpwd(t_data *data, const char *path)
{
	if (ft_strcmp(path, "-") == 0)
	{
		if (data->oldpwd == NULL || ft_strlen(data->oldpwd) == 0)
		{
			printf("bash: cd: OLDPWD not set\n");
			return (NULL);
		}
		printf("%s\n", data->oldpwd);
		return (data->oldpwd);
	}
	return (path);
}

int	change_directory(const char *path, char *expanded_path)
{
	if (chdir(path) != 0)
	{
		perror("bash");
		free(expanded_path);
		return (0);
	}
	return (1);
}

void	update_pwd_and_oldpwd(t_data *data)
{
	char	cwd[PATH_MAX];

	if (data->pwd)
	{
		free(data->oldpwd);
		data->oldpwd = ft_strdup(data->pwd);
		update_env_var(data, "OLDPWD", data->oldpwd);
	}
	if (getcwd(cwd, sizeof(cwd)) != NULL)
	{
		free(data->pwd);
		data->pwd = ft_strdup(cwd);
		update_env_var(data, "PWD", data->pwd);
	}
	else
		perror("getcwd() error after chdir");
}

void	cd_builtin(t_data *data, const char *path)
{
	char	*expanded_path;

	expanded_path = NULL;
	path = handle_cd_home(data, path);
	g_last_exit_status = 1;
	if (!path)
		return ;
	path = handle_cd_oldpwd(data, path);
	if (!path)
		return ;
	if (!change_directory(path, expanded_path))
		return ;
	g_last_exit_status = 0;
	update_pwd_and_oldpwd(data);
	free(expanded_path);
}
