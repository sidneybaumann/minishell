/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/19 17:34:24 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/18 16:48:13 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	handle_syntax_error(void)
{
	printf("bash: syntax error near unexpected token `newline'\n");
	g_last_exit_status = 258;
	return ;
}

void	handle_heredoc(t_token **head, t_command *current_command)
{
	int	fd;

	if (*head && ft_strcmp((*head)->type, "INFILE") == 0)
	{
		fd = ft_atoi((*head)->content);
		if (current_command->infile != STDIN_FILENO)
			close(current_command->infile);
		current_command->infile = fd;
	}
	else
		handle_syntax_error();
}

int	handle_file_input(t_token **head, t_command *current_command)
{
	int	fd;

	*head = (*head)->next;
	if (*head && ft_strcmp((*head)->type, "FILE") == 0)
	{
		fd = open((*head)->content, O_RDONLY);
		if (fd == -1)
		{
			free(current_command->data->user_input);
			check_open_fail();
			return (42);
		}
		if (current_command->infile != STDIN_FILENO)
			close(current_command->infile);
		current_command->infile = fd;
	}
	else
		handle_syntax_error();
	return (0);
}

int	handle_input_redirection(t_token **head,
	t_command *current_command, int is_infile)
{
	if (is_infile)
		handle_heredoc(head, current_command);
	else
		if (handle_file_input(head, current_command) == 42)
			return (42);
	return (0);
}

int	handle_output_redirection(t_token **head,
	t_command *current_command, int is_append)
{
	int	fd;
	int	flags;

	*head = (*head)->next;
	if (*head && ft_strcmp((*head)->type, "FILE") == 0)
	{
		if (is_append)
			flags = O_WRONLY | O_CREAT | O_APPEND;
		else
			flags = O_WRONLY | O_CREAT | O_TRUNC;
		fd = open((*head)->content, flags, 0644);
		if (fd == -1)
		{
			free(current_command->data->user_input);
			check_open_fail();
			return (42);
		}
		if (current_command->outfile != STDOUT_FILENO)
			close(current_command->outfile);
		current_command->outfile = fd;
	}
	else
		handle_syntax_error();
	return (0);
}
