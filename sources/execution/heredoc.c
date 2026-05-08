/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/17 14:34:42 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/13 10:37:17 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	set_pipe_and_fork(int fd[2], pid_t *pid)
{
	if (pipe(fd) == -1)
		error(PIPE_ERR, 1);
	*pid = fork();
	if (*pid == -1)
	{
		perror("fork error");
		error(FORK_ERR, 1);
	}
}

static void	handle_heredoc_child(int fd[2], char *here_doc_string)
{
	close(fd[0]);
	if (write(fd[1], here_doc_string, ft_strlen(here_doc_string)) == -1)
	{
		close(fd[1]);
		error(WRITE_FAIL, 1);
	}
	close(fd[1]);
	exit(EXIT_SUCCESS);
}

int	get_heredoc_fd(char *here_doc_string)
{
	int		fd[2];
	pid_t	pid;
	int		status;

	if (pipe(fd) == -1)
		error(PIPE_ERR, 1);
	pid = fork();
	if (pid == -1)
	{
		perror("fork error");
		error(FORK_ERR, 1);
	}
	if (pid == 0)
		handle_heredoc_child(fd, here_doc_string);
	else
	{
		close(fd[1]);
		waitpid(pid, &status, 0);
		if (WIFEXITED(status) && WEXITSTATUS(status) != 0)
			error(WRITE_FAIL, 1);
	}
	return (fd[0]);
}

char	*append_with_newline(char *dest, const char *src)
{
	char	*new_dest;
	int		new_length;

	new_length = ft_strlen(dest) + ft_strlen(src) + 2;
	new_dest = malloc(new_length);
	if (!new_dest)
	{
		error(MALLOC_FAIL, -1);
		return (NULL);
	}
	ft_strlcpy(new_dest, dest, new_length);
	ft_strlcat(new_dest, src, new_length);
	ft_strlcat(new_dest, "\n", new_length);
	return (new_dest);
}

bool	is_word_in_quotes(const char *input)
{
	const char	*ptr;
	char		quote_char;

	ptr = ft_strnstr(input, "<<", ft_strlen(input));
	if (!ptr)
		return (false);
	ptr += 2;
	while (is_space(*ptr))
		ptr++;
	if (*ptr != '\'' && *ptr != '\"')
		return (false);
	quote_char = *ptr;
	ptr++;
	if (*ptr == quote_char || *ptr == '\0')
		return (false);
	while (*ptr != '\0' && *ptr != quote_char)
		ptr++;
	if (*ptr != quote_char)
		return (false);
	ptr++;
	if (!is_space(*ptr) && *ptr != '\0')
		return (false);
	return (true);
}
