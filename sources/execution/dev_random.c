/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution_utilities.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/17 14:34:35 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/18 09:40:34 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	update_last_argument_and_env(t_data *data)
{
	char	*last_arg_start;

	if (!data->has_redirection || !data->has_pipe)
	{
		last_arg_start = ft_strrchr(data->user_input, ' ');
		if (last_arg_start)
			update_last_argument(data, last_arg_start + 1);
		else
			update_last_argument(data, data->user_input);
		if (data->last_arg)
			update_env_var(data, "_", data->last_arg);
	}
	else
		update_last_argument(data, NULL);
}

char	*find_dev_random_pos(char *user_input)
{
	const char	*targets[] = {"< /dev/random", "< /dev/urandom"};
	char		*dev_pos;
	int			i;

	i = 0;
	while (i < 2)
	{
		dev_pos = ft_strnstr(user_input, targets[i], ft_strlen(user_input));
		if (dev_pos)
			return (dev_pos);
		i++;
	}
	return (NULL);
}

void	replace_dev_random_in_user_input(char **user_input)
{
	char		*new_input;
	char		*dev_pos;
	size_t		new_len;

	if (!user_input || !*user_input)
		return ;
	dev_pos = find_dev_random_pos(*user_input);
	if (!dev_pos)
		return ;
	new_len = ft_strlen(*user_input) - 2;
	new_input = malloc(new_len + 1);
	if (!new_input)
	{
		error(MALLOC_FAIL, -1);
		return ;
	}
	ft_strlcpy(new_input, *user_input, dev_pos - *user_input + 1);
	ft_strlcat(new_input, dev_pos + 2, new_len + 1);
	free(*user_input);
	*user_input = new_input;
	replace_dev_random_in_user_input(user_input);
}

// void	replace_dev_random_in_user_input(char **user_input)
// {
// 	char		*new_input;
// 	char		*dev_pos;
// 	const char	*target_random = "< /dev/random";
// 	const char	*target_urandom = "< /dev/urandom";
// 	size_t		new_len;

// 	if (!user_input || !*user_input)
// 		return ;
// 	dev_pos = ft_strnstr(*user_input, target_random, ft_strlen(*user_input));
// 	if (!dev_pos)
// 		dev_pos = ft_strnstr(*user_input, target_urandom,
// 				ft_strlen(*user_input));
// 	if (!dev_pos)
// 		return ;
// 	new_len = ft_strlen(*user_input) - 2;
// 	new_input = malloc(new_len + 1);
// 	if (!new_input)
// 	{
// 		error(MALLOC_FAIL, -1);
// 		return ;
// 	}
// 	ft_strlcpy(new_input, *user_input, dev_pos - *user_input + 1);
// 	ft_strlcat(new_input, dev_pos + 2, new_len + 1);
// 	free(*user_input);
// 	*user_input = new_input;
// 	replace_dev_random_in_user_input(user_input);
// }
