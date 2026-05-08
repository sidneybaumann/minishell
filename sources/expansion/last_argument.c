/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   last_argument.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/28 18:20:41 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/18 09:58:03 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	update_last_argument(t_data *data, char *last_arg)
{
	if (data->has_redirection || data->has_pipe)
	{
		if (data->last_arg)
			free(data->last_arg);
		data->last_arg = NULL;
		return ;
	}
	if (data->last_arg)
		free(data->last_arg);
	if (last_arg)
		data->last_arg = ft_strdup(last_arg);
	else
		data->last_arg = ft_strdup("");
}

void	expand_last_argument(t_data *data, t_expansion_ctx *ctx)
{
	size_t	last_arg_len;
	size_t	offset;

	if (data->last_arg)
	{
		last_arg_len = ft_strlen(data->last_arg);
		if ((*ctx->write_ptr - *ctx->result)
			+ last_arg_len >= *ctx->result_size)
		{
			*ctx->result_size += last_arg_len;
			offset = *ctx->write_ptr - *ctx->result;
			*ctx->result = ft_realloc(*ctx->result, *ctx->result_size);
			if (!*ctx->result)
				return ;
			*ctx->write_ptr = *ctx->result + offset;
		}
		ft_strlcpy(*ctx->write_ptr, data->last_arg, last_arg_len + 1);
		*ctx->write_ptr += last_arg_len;
	}
	else
	{
		**ctx->write_ptr = '\n';
		(*ctx->write_ptr)++;
	}
	(*ctx->ptr)++;
}
