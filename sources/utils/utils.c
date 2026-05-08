/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/17 14:32:10 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/18 15:50:22 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	skip_spaces(const char **str)
{
	while (is_space(**str))
		(*str)++;
}

int	get_number_of_commands(t_command *command_list)
{
	int			last_id;
	t_command	*current;

	last_id = 0;
	current = command_list;
	while (current)
	{
		if (current->cmd_id > last_id)
			last_id = current->cmd_id;
		current = current->next;
	}
	return (last_id);
}

char	*classify_token(char *token)
{
	if (ft_strcmp(token, ">>") == 0)
		return (ft_strdup("APPEND_REDIRECT"));
	else if (ft_strcmp(token, ">") == 0)
		return (ft_strdup("OUTPUT_REDIRECT"));
	else if (ft_strcmp(token, "<") == 0)
		return (ft_strdup("INPUT_REDIRECT"));
	else if (ft_strcmp(token, "<<") == 0)
		return (ft_strdup("HEREDOC"));
	else if (ft_strcmp(token, "|") == 0)
		return (ft_strdup("PIPE"));
	return (ft_strdup("WORD"));
}

void	usage(int ac, char **av)
{
	if (ac > 1)
	{
		if (ft_strcmp(av[1], "--help") == 0)
		{
			ft_putstr_fd(
				"Please run the program without arguments.\n", 1);
			exit(0);
		}
		error_exit("usage: ./minishell\n", 1);
	}
}

void	*ft_realloc(void *ptr, size_t new_size)
{
	void	*new_ptr;

	if (new_size == 0)
	{
		free(ptr);
		return (NULL);
	}
	if (ptr == NULL)
	{
		new_ptr = malloc(new_size);
		if (new_ptr == NULL)
			error(MALLOC_FAIL, -1);
		return (new_ptr);
	}
	new_ptr = malloc(new_size);
	if (new_ptr == NULL)
	{
		error(MALLOC_FAIL, -1);
		return (NULL);
	}
	ft_memcpy(new_ptr, ptr, new_size);
	free(ptr);
	return (new_ptr);
}
