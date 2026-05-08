/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_builtin.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/06 10:45:58 by fsan-vic          #+#    #+#             */
/*   Updated: 2024/12/19 13:43:11 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h" 

int	is_valid_var(const char *name)
{
	int	i;

	if (!name || (!ft_isalpha(name[0]) && name[0] != '_'))
		return (0);
	i = 1;
	while (name[i] && name[i] != '=')
	{
		if (!ft_isalnum(name[i]) && name[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

void	print_export(t_data *data)
{
	int		i;
	char	*equal_sign;

	i = 0;
	while (data->env[i])
	{
		equal_sign = ft_strchr(data->env[i], '=');
		if (equal_sign)
			printf("declare -x %.*s=\"%s\"\n",
				(int)(equal_sign - data->env[i]), data->env[i], equal_sign + 1);
		else
			printf("declare -x %s\n", data->env[i]);
		i++;
	}
	i = 0;
	while (data->exported_vars && data->exported_vars[i])
	{
		printf("declare -x %s\n", data->exported_vars[i]);
		i++;
	}
}

void	add_env_variable(t_data *data, const char *arg)
{
	int	i;

	if (!is_valid_var(arg))
		return ;
	i = 0;
	while (data->env[i])
	{
		if (ft_strncmp(data->env[i], arg, ft_strlen(arg)) == 0
			&& data->env[i][ft_strlen(arg)] == '=')
			return ;
		i++;
	}
	update_env_var(data, arg, "");
}

void	add_to_exported_vars(t_data *data, const char *name)
{
	int		i;
	char	**new_exported_vars;

	if (!is_valid_var(name))
		return ;
	i = 0;
	while (data->exported_vars && data->exported_vars[i])
	{
		if (ft_strcmp(data->exported_vars[i], name) == 0)
			return ;
		i++;
	}
	new_exported_vars
		= ft_realloc(data->exported_vars, (i + 2) * sizeof(char *));
	if (!new_exported_vars)
	{
		error(REALLOC_FAIL, -1);
		return ;
	}
	data->exported_vars = new_exported_vars;
	if (data->exported_vars[i])
		free(data->exported_vars[i]);
	data->exported_vars[i] = ft_strdup(name);
	data->exported_vars[i + 1] = NULL;
}

void	export_builtin(t_data *data, const char *arg)
{
	g_last_exit_status = 0;
	if (!arg)
	{
		print_export(data);
		return ;
	}
	if (!is_valid_var(arg))
	{
		printf("bash: export: `%s': not a valid identifier\n", arg);
		g_last_exit_status = 1;
		return ;
	}
	if (ft_strchr(arg, '='))
		update_env_variable(data, arg);
	else
		add_to_exported_vars(data, arg);
}
