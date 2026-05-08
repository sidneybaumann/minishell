/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_status.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/28 18:30:43 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/18 16:48:13 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	expand_exit_status(t_expansion_ctx *ctx)
{
	size_t	status_len;
	char	*status_str;
	size_t	offset;

	status_str = ft_itoa(g_last_exit_status);
	if (!status_str)
		error("Memory allocation failed for status_str", 1);
	status_len = ft_strlen(status_str);
	if ((*ctx->write_ptr - *ctx->result) + status_len >= *ctx->result_size)
	{
		*ctx->result_size += status_len;
		offset = *ctx->write_ptr - *ctx->result;
		*ctx->result = ft_realloc(*ctx->result, *ctx->result_size);
		if (!*ctx->result)
		{
			error(REALLOC_FAIL, -1);
			free(status_str);
			return ;
		}
		*ctx->write_ptr = *ctx->result + offset;
	}
	ft_strlcpy(*ctx->write_ptr, status_str, status_len + 1);
	*ctx->write_ptr += status_len;
	free(status_str);
	(*ctx->ptr)++;
}

// void	expand_exit_status(char **ptr, char **write_ptr, char **result,
// 	size_t *result_size)
// {
// 	size_t	status_len;
// 	char	*status_str;

// 	status_str = ft_itoa(last_exit_status);
// 	if (!status_str)
// 		error("Memory allocation failed for status_str", 1);
// 	status_len = ft_strlen(status_str);
// 	if ((*write_ptr - *result) + status_len >= *result_size)
// 	{
// 		*result_size += status_len;
// 		*result = realloc(*result, *result_size);
// 		if (!*result)
// 		{
// 			perror("Memory reallocation failed");
// 			free(status_str);
// 			exit(1);
// 		}
// 		*write_ptr = *result + ft_strlen(*result);
// 	}
// 	ft_strlcpy(*write_ptr, status_str, status_len + 1);
// 	*write_ptr += status_len;
// 	free(status_str);
// 	(*ptr)++;
// }

int	minishell_exit(int status)
{
	int	final_status;

	final_status = 0;
	if (WIFEXITED(status) && WEXITSTATUS(status) != 0)
		final_status = WEXITSTATUS(status);
	return (final_status);
}
