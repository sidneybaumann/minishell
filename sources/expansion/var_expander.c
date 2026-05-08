/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   var_expander.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/13 14:57:12 by fsan-vic          #+#    #+#             */
/*   Updated: 2024/12/18 15:25:19 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include <readline/history.h>

int	validate_expansion_ctx(t_expansion_ctx *ctx)
{
	if (!ctx->ptr || !*ctx->ptr || !ctx->write_ptr || !*ctx->write_ptr
		|| !ctx->result || !*ctx->result)
	{
		printf("Error: Null pointer encountered\n");
		return (0);
	}
	return (1);
}

void	resize_result_buffer(char **result,
		size_t *result_size, char **write_ptr)
{
	size_t	offset;

	offset = *write_ptr - *result;
	*result_size *= 2;
	*result = ft_realloc(*result, *result_size);
	if (!*result)
	{
		error(REALLOC_FAIL, -1);
		return ;
	}
	*write_ptr = *result + offset;
}

void	process_character(t_data *data, t_expansion_ctx *ctx)
{
	if (!validate_expansion_ctx(ctx))
		return ;
	if ((size_t)((*ctx->write_ptr - *ctx->result) + 1) >= *ctx->result_size)
		resize_result_buffer(ctx->result, ctx->result_size, ctx->write_ptr);
	if (handle_quotes(data, ctx))
		return ;
	if (**ctx->ptr == ' ')
	{
		*(*ctx->write_ptr)++ = **ctx->ptr;
		(*ctx->ptr)++;
		return ;
	}
	if (**ctx->ptr == '~' && !data->in_single_quotes && !data->in_double_quotes)
	{
		expand_tilde(data, ctx);
		return ;
	}
	if (**ctx->ptr == '$' && (data->in_double_quotes
			|| !data->in_single_quotes))
	{
		handle_var_expansion(data, ctx);
		return ;
	}
	*(*ctx->write_ptr)++ = **ctx->ptr;
	(*ctx->ptr)++;
}

// int	process_input_with_ctx(t_data *data, char **input_copy,
// 	char **result, size_t *result_size)
// {
// 	char			*write_ptr;
// 	char			*ptr;
// 	t_expansion_ctx	ctx;

// 	ptr = *input_copy;
// 	write_ptr = *result;
// 	ctx = init_expansion_ctx(&ptr, &write_ptr, result, result_size);
// 	while (*ptr != '\0')
// 		process_character(data, &ctx);
// 	*write_ptr = '\0';
// 	return (0);
// }

// void	handle_variables(t_data *data)
// {
// 	size_t	result_size;
// 	char	*input_copy;
// 	char	*result;

// 	input_copy = ft_strdup(data->user_input);
// 	if (!input_copy)
// 	{
// 		error(STRDUP_FAIL, -1);
// 		return ;
// 	}
// 	result = allocate_result_buffer(input_copy, &result_size);
// 	if (!result)
// 	{
// 		free(input_copy);
// 		return ;
// 	}
// 	if (!process_input_with_ctx(data, &input_copy, &result, &result_size))
// 	{
// 		free(result);
// 		free(input_copy);
// 		return ;
// 	}
// 	free(data->user_input);
// 	data->user_input = result;
// 	free(input_copy);
// }

void	process_input_with_ctx(t_data *data, char **input_copy,
	char **result, size_t *result_size)
{
	char			*write_ptr;
	char			*ptr;
	t_expansion_ctx	ctx;

	ptr = *input_copy;
	write_ptr = *result;
	ctx = init_expansion_ctx(&ptr, &write_ptr, result, result_size);
	while (*ptr != '\0')
		process_character(data, &ctx);
	*write_ptr = '\0';
}

void	handle_variables(t_data *data)
{
	size_t	result_size;
	char	*input_copy;
	char	*result;

	input_copy = ft_strdup(data->user_input);
	if (!input_copy)
		error(STRDUP_FAIL, -1);
	result = allocate_result_buffer(input_copy, &result_size);
	if (!result)
	{
		free(input_copy);
		error(MALLOC_FAIL, -1);
		return ;
	}
	process_input_with_ctx(data, &input_copy, &result, &result_size);
	free(data->user_input);
	data->user_input = result;
	free(input_copy);
	input_copy = NULL;
}
