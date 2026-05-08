/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_heredoc.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 17:41:06 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/19 13:42:18 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

t_heredoc_data	extract_delimiter(const t_token *delimiter)
{
	t_heredoc_data	heredoc_data;

	heredoc_data.is_quoted = delimiter->is_heredoc_string;
	heredoc_data.delimiter = ft_strdup(delimiter->content);
	return (heredoc_data);
}

char	*process_heredoc_content(t_token *delimiter, t_data *data)
{
	t_heredoc_data	heredoc_data;
	char			*heredoc_str;

	heredoc_data = extract_delimiter(delimiter);
	if (heredoc_data.is_quoted)
		heredoc_str = (get_heredoc_str(heredoc_data.delimiter, NULL));
	else
		heredoc_str = (get_heredoc_str(heredoc_data.delimiter, data));
	free(heredoc_data.delimiter);
	return (heredoc_str);
}

int	create_heredoc_fd(const char *heredoc_content)
{
	int		fd;
	char	*mutable_content;

	mutable_content = ft_strdup(heredoc_content);
	fd = get_heredoc_fd(mutable_content);
	free(mutable_content);
	if (fd == -1)
	{
		printf("bash: error creating heredoc file descriptor\n");
		return (-1);
	}
	return (fd);
}

void	update_heredoc_token(t_token *current,
	int fd, t_token **head, t_token *delimiter)
{
	(void)delimiter;
	(void)head;
	free(current->content);
	current->content = ft_itoa(fd);
	if (current->type)
		free(current->type);
	current->type = ft_strdup("INFILE");
}

void	handle_quoted_content(const char **input,
	t_tokenizer_context *context)
{
	process_quoted_content(input, &context->state);
	if (context->type)
	{
		free(context->type);
		context->type = NULL;
	}
	context->type = ft_strdup("STRING");
}
