/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   var_expander_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/13 14:57:12 by fsan-vic          #+#    #+#             */
/*   Updated: 2024/12/18 14:18:35 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	expand_env_variable(t_data *data, t_expansion_ctx *ctx)
{
	char	var_name[256];
	char	*var_value;
	size_t	var_value_len;
	size_t	offset;

	get_env_variable_name(ctx->ptr, var_name);
	var_value = my_getenv(data, var_name);
	if (var_value)
	{
		var_value_len = ft_strlen(var_value);
		while ((*ctx->write_ptr - *ctx->result)
			+ var_value_len + 1 >= *ctx->result_size)
		{
			offset = *ctx->write_ptr - *ctx->result;
			*ctx->result_size *= 2;
			*ctx->result = ft_realloc(*ctx->result, *ctx->result_size);
			if (!*ctx->result)
				return ;
			*ctx->write_ptr = *ctx->result + offset;
		}
		ft_strlcpy(*ctx->write_ptr, var_value, var_value_len + 1);
		*ctx->write_ptr += var_value_len;
	}
}

void	handle_var_expansion(t_data *data, t_expansion_ctx *ctx)
{
	if (**ctx->ptr == '$')
	{
		(*ctx->ptr)++;
		if (**ctx->ptr == '?')
		{
			expand_exit_status(ctx);
			return ;
		}
		if (**ctx->ptr == '_')
		{
			expand_last_argument(data, ctx);
			return ;
		}
		if (ft_isalnum(**ctx->ptr))
		{
			expand_env_variable(data, ctx);
			return ;
		}
		*(*ctx->write_ptr)++ = '$';
	}
}

char	*allocate_result_buffer(const char *input_copy, size_t *result_size)
{
	char	*result;

	*result_size = ft_strlen(input_copy) * 2 + 1;
	result = malloc(*result_size);
	if (!result)
	{
		error(MALLOC_FAIL, -1);
		return (NULL);
	}
	return (result);
}

t_expansion_ctx	init_expansion_ctx(char **ptr, char **write_ptr,
						char **result, size_t *result_size)
{
	t_expansion_ctx	ctx;

	ctx.ptr = ptr;
	ctx.write_ptr = write_ptr;
	ctx.result = result;
	ctx.result_size = result_size;
	return (ctx);
}

char	*expand_dollar(const char *input, t_data *data)
{
	size_t			result_size;
	char			*result;
	char			*write_ptr;
	char			*read_ptr;
	t_expansion_ctx	ctx;

	result = allocate_result_buffer(input, &result_size);
	if (!result)
		return (NULL);
	read_ptr = (char *)input;
	write_ptr = result;
	ctx = init_expansion_ctx(&read_ptr, &write_ptr, &result, &result_size);
	while (*read_ptr)
	{
		if (*read_ptr == '$')
			handle_var_expansion(data, &ctx);
		else
			*write_ptr++ = *read_ptr++;
	}
	*write_ptr = '\0';
	return (result);
}
