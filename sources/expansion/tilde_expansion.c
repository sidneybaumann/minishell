/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tilde_expansion.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/28 18:28:59 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/16 09:55:17 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

const char	*expand_plus_minus_tilde(const char *dir, size_t *ptr_increment)
{
	(*ptr_increment)++;
	if (dir)
		return (dir);
	return ("");
}

const char	*determine_tilde_expansion(t_data *data, char **ptr,
	size_t *ptr_increment, int *need_slash)
{
	const char	*home_env;

	home_env = my_getenv(data, "HOME");
	if (!home_env)
		home_env = "";
	if ((*ptr != data->user_input && *(*ptr - 1) != ' ')
		|| ((*ptr)[1] != '\0' && (*ptr)[1] != ' ' && (*ptr)[1] != '/' &&
		(*ptr)[1] != '+' && (*ptr)[1] != '-'))
		return ("~");
	if ((*ptr)[1] == '+')
		return (expand_plus_minus_tilde(data->pwd, ptr_increment));
	if ((*ptr)[1] == '-')
		return (expand_plus_minus_tilde(data->oldpwd, ptr_increment));
	if ((*ptr)[*ptr_increment] != '\0' && (*ptr)[*ptr_increment] != '/' &&
		!is_space((*ptr)[*ptr_increment]))
		*need_slash = 1;
	return (home_env);
}

int	handle_quoted_tilde(t_data *data, t_expansion_ctx *ctx)
{
	if (data->in_single_quotes || data->in_double_quotes)
	{
		**ctx->write_ptr = '~';
		(*ctx->write_ptr)++;
		(*ctx->ptr)++;
		return (1);
	}
	return (0);
}

void	resize_buffer_if_needed(t_expansion_ctx *ctx, size_t required_len)
{
	size_t	offset;

	offset = *ctx->write_ptr - *ctx->result;
	while (offset + required_len + 1 >= *ctx->result_size)
	{
		*ctx->result_size *= 2;
		*ctx->result = ft_realloc(*ctx->result, *ctx->result_size);
		if (!*ctx->result)
		{
			error(REALLOC_FAIL, -1);
			return ;
		}
		*ctx->write_ptr = *ctx->result + offset;
	}
}

void	expand_tilde(t_data *data, t_expansion_ctx *ctx)
{
	const char	*tilde_result;
	size_t		ptr_increment;
	int			need_slash;
	size_t		expansion_len;
	size_t		additional_length;

	ptr_increment = 1;
	need_slash = 0;
	additional_length = 0;
	if (handle_quoted_tilde(data, ctx))
		return ;
	tilde_result = determine_tilde_expansion(data, ctx->ptr,
			&ptr_increment, &need_slash);
	expansion_len = ft_strlen(tilde_result);
	if (need_slash)
		additional_length = 1;
	resize_buffer_if_needed(ctx, expansion_len + additional_length);
	ft_strlcpy(*ctx->write_ptr, tilde_result, expansion_len + 1);
	*ctx->write_ptr += expansion_len;
	if (need_slash)
		*(*ctx->write_ptr)++ = '/';
	*ctx->ptr += ptr_increment;
	**ctx->write_ptr = '\0';
}
