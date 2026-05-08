/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/17 14:35:15 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/19 13:42:36 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	handle_pipe_token(const char **input, t_tokenizer_context *context)
{
	char	pipe_token[2];

	pipe_token[0] = '|';
	pipe_token[1] = '\0';
	if (context->state.token_size > 0)
		finalize_token(context);
	if (context->type)
		free(context->type);
	context->type = classify_token(pipe_token);
	append_separate_token(context, pipe_token, 1);
	(*input)++;
	context->state.token = (char *)malloc(1);
	if (!context->state.token)
	{
		error(MALLOC_FAIL, -1);
		return ;
	}
	context->state.token[0] = '\0';
	context->state.token_size = 0;
}

void	finalize_last_token(t_tokenizer_context *context)
{
	t_token	*new_node;

	if (context->state.token_size > 0)
	{
		new_node = create_node(context->id++, context->type,
				context->state.token);
		append_node(context->head, new_node);
	}
}

void	append_separate_token(t_tokenizer_context *context,
	const char *start, size_t length)
{
	t_token	*new_node;
	char	*token_type;

	context->state.token = (char *)ft_realloc(context->state.token,
			context->state.token_size + length + 1);
	if (!context->state.token)
	{
		error(REALLOC_FAIL, -1);
		return ;
	}
	ft_strlcat(context->state.token, start,
		context->state.token_size + length + 1);
	context->state.token_size += length;
	token_type = classify_token(context->state.token);
	new_node = create_node(context->id, token_type, context->state.token);
	free(token_type);
	append_node(context->head, new_node);
	free(context->state.token);
	context->state.token = NULL;
	context->state.token_size = 0;
	context->id++;
}
