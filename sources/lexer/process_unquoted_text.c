/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_unquoted_text.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 10:06:46 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/19 13:42:21 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	initialize_token_state(t_tokenizer_state *state)
{
	state->token = (char *)malloc(1);
	if (!state->token)
	{
		error(MALLOC_FAIL, -1);
		state->token_size = 0;
		return ;
	}
	state->token[0] = '\0';
	state->token_size = 0;
}

void	handle_operator_sequence(const char **input,
	t_tokenizer_context *context)
{
	const char	*start;
	size_t		length;
	char		operator_token[3];

	start = *input;
	length = 1;
	(*input)++;
	if (check_consecutive_operators(input, start, &length) == 1)
	{
		g_last_exit_status = 258;
		return ;
	}
	ft_memset(operator_token, 0, sizeof(operator_token));
	ft_strlcpy(operator_token, start, length + 1);
	if (context->type)
		free(context->type);
	context->type = classify_token(operator_token);
	append_separate_token(context, operator_token, length);
	initialize_token_state(&context->state);
}

void	process_unquoted_content(const char **input,
	t_tokenizer_context *context)
{
	if (context->type)
	{
		free(context->type);
		context->type = NULL;
	}
	if (is_operator_char(**input))
		handle_operator_sequence(input, context);
	else
		handle_non_operator_sequence(input, &context->state, &context->type);
}

// void	process_unquoted_content(const char **input,
// 	t_tokenizer_context *context)
// {
// 	const char	*start;
// 	size_t		length;
// 	char		operator_token[3];

// 	start = *input;
// 	length = 0;
// 	if (is_operator_char(*start))
// 	{
// 		length = 1;
// 		(*input)++;
// 		if (check_consecutive_operators(input, start, &length) == 1)
// 		{
// 			last_exit_status = 258;
// 			return ;
// 		}
// 		ft_memset(operator_token, 0, sizeof(operator_token));
// 		ft_strlcpy(operator_token, start, length + 1);
// 		if (context->type)
// 			free(context->type);
// 		context->type = classify_token(operator_token);
// 		append_separate_token(context, operator_token, length);
// 		context->state.token = (char *)malloc(1);
// 		if (!context->state.token)
// 		{
// 			error(MALLOC_FAIL, -1);
// 			context->state.token_size = 0;
// 			return ;
// 		}
// 		context->state.token[0] = '\0';
// 		context->state.token_size = 0;
// 	}
// 	else
// 	{
// 		if (context->type)
// 			free(context->type);
// 		handle_non_operator_sequence(input, &context->state, &context->type);
// 	}
// }
