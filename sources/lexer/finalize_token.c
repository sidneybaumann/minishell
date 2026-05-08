/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   finalize_token.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 17:33:16 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/19 13:42:13 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	handle_empty_token(t_tokenizer_context *cxt)
{
	t_token	*new_node;

	if (ft_strcmp(cxt->type, "STRING") == 0)
	{
		new_node = create_node(cxt->id++, "EMPTY_STRING", cxt->state.token);
		append_node(cxt->head, new_node);
		free(cxt->state.token);
		cxt->state.token = (char *)malloc(1);
		if (!cxt->state.token)
		{
			ultimate_free(NULL, NULL, &new_node);
			return (error(MALLOC_FAIL, -1));
		}
		cxt->state.token[0] = '\0';
		cxt->state.token_size = 0;
	}
	return (0);
}

int	should_ignore_token(t_tokenizer_context *cxt)
{
	return (cxt->state.token_size == 0 && cxt->type != NULL
		&& (ft_strcmp(cxt->type, "INPUT_REDIRECT") == 0
			|| ft_strcmp(cxt->type, "OUTPUT_REDIRECT") == 0
			|| ft_strcmp(cxt->type, "HEREDOC") == 0
			|| ft_strcmp(cxt->type, "APPEND_REDIRECT") == 0
			|| ft_strcmp(cxt->type, "PIPE") == 0));
}

void	create_and_append_token(t_tokenizer_context *cxt)
{
	t_token	*new_node;

	if (cxt->state.token_size > 0 && cxt->type != NULL)
	{
		new_node = create_node(cxt->id++, cxt->type, cxt->state.token);
		if (!new_node)
		{
			error(MALLOC_FAIL, -1);
			return ;
		}
		append_node(cxt->head, new_node);
	}
}

int	reset_token_state(t_tokenizer_context *cxt)
{
	free(cxt->state.token);
	cxt->state.token = (char *)malloc(1);
	if (!cxt->state.token)
	{
		free_tokenizer_context(cxt);
		return (error(MALLOC_FAIL, -1));
	}
	cxt->state.token[0] = '\0';
	cxt->state.token_size = 0;
	return (0);
}

int	finalize_token(t_tokenizer_context *cxt)
{
	if (cxt->state.token == NULL)
		return (error("Tokenization failed", 1));
	else if (cxt->state.token_size == 0 && cxt->type != NULL)
	{
		if (handle_empty_token(cxt) != 0)
			return (-1);
	}
	else if (should_ignore_token(cxt))
		return (1);
	else
		create_and_append_token(cxt);
	if (reset_token_state(cxt) != 0)
		return (-1);
	return (0);
}
