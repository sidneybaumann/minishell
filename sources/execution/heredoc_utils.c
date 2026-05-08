/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/27 10:04:48 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/17 08:50:47 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

char	*process_heredoc_line(char *line, int expand_variables,
	t_data *data)
{
	char	*expanded;

	if (expand_variables)
	{
		expanded = expand_dollar(line, data);
		free(line);
		return (expanded);
	}
	return (line);
}

int	check_heredoc_delimiter(char *buffer, char *limiter,
	char **dest)
{
	if (!buffer)
	{
		free(*dest);
		*dest = NULL;
		return (1);
	}
	if (ft_strncmp(limiter, buffer, ft_strlen(limiter)) == 0
		&& buffer[ft_strlen(limiter)] == '\0')
	{
		free(buffer);
		return (1);
	}
	return (0);
}

static int	handle_heredoc_delimiter(char *buffer, char *limiter, char **dest)
{
	if (!buffer)
	{
		free(*dest);
		*dest = NULL;
		return (1);
	}
	if (ft_strncmp(limiter, buffer, ft_strlen(limiter)) == 0
		&& buffer[ft_strlen(limiter)] == '\0')
	{
		free(buffer);
		return (1);
	}
	return (0);
}

char	*get_heredoc_str(char *limiter, t_data *data)
{
	char	*buffer;
	char	*dest;
	char	*temp;
	int		expand_variables;

	dest = ft_strdup("");
	if (!dest)
		return (NULL);
	expand_variables = (data != NULL);
	while (1)
	{
		buffer = readline("> ");
		if (handle_heredoc_delimiter(buffer, limiter, &dest))
			break ;
		buffer = process_heredoc_line(buffer, expand_variables, data);
		temp = dest;
		dest = append_with_newline(dest, buffer);
		free(temp);
		free(buffer);
	}
	return (dest);
}
