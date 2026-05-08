/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quote_management.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/19 18:30:41 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/19 13:42:23 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	process_quoted_content(const char **input, t_tokenizer_state *state)
{
	char		quote_char;
	const char	*start;
	size_t		length;

	while (is_quote(**input))
	{
		quote_char = **input;
		(*input)++;
		start = *input;
		length = 0;
		while (**input && **input != quote_char)
		{
			length++;
			(*input)++;
		}
		if (**input == quote_char)
			(*input)++;
		state->token_size += length;
		state->token = (char *)ft_realloc(state->token, state->token_size + 1);
		if (!state->token)
			return ;
		ft_strlcat(state->token, start, state->token_size + 1);
	}
}

int	handle_consecutive_operators(int consecutive_count, const char *start)
{
	if (consecutive_count >= 3 && (*start == '<' || *start == '>'))
	{
		if (consecutive_count == 3)
			printf(SYNTAX_ERR" '%c'\n", *start);
		else if (consecutive_count >= 4)
			printf(SYNTAX_ERR" '%c%c'\n", *start, *start);
		return (1);
	}
	return (0);
}

int	check_consecutive_operators(const char **input,
	const char *start, size_t *length)
{
	int			consecutive_count;
	const char	*temp;

	consecutive_count = 1;
	while (**input == *start)
	{
		consecutive_count++;
		(*input)++;
		(*length)++;
	}
	if (handle_consecutive_operators(consecutive_count, start))
		return (1);
	if (*start == '<' && (**input == '\0' || is_space(**input)
			|| is_operator_char(**input)))
	{
		temp = *input;
		while (is_space(*temp))
			temp++;
		if (!is_operator_char(*temp) && *temp != '\0')
			return (0);
		printf(SYNTAX_ERR" near unexpected token `newline'\n");
		return (1);
	}
	return (0);
}

// int	check_consecutive_operators(const char **input,
// 	const char *start, size_t *length)
// {
// 	int			consecutive_count;
// 	const char	*temp;

// 	consecutive_count = 1;
// 	while (**input == *start)
// 	{
// 		consecutive_count++;
// 		(*input)++;
// 		(*length)++;
// 	}
// 	if (consecutive_count >= 3 && (*start == '<' || *start == '>'))
// 	{
// 		if (consecutive_count == 3)
// 			printf(SYNTAX_ERR" '%c'\n", *start);
// 		else if (consecutive_count >= 4)
// 			printf(SYNTAX_ERR" '%c%c'\n", *start, *start);
// 		return (1);
// 	}
// 	if (*start == '<' && (**input == '\0' || is_space(**input)
// 			|| is_operator_char(**input)))
// 	{
// 		temp = *input;
// 		while (is_space(*temp))
// 			temp++;
// 		if (!is_operator_char(*temp) && *temp != '\0')
// 			return (0);
// 		printf(SYNTAX_ERR" near unexpected token `newline'\n");
// 		return (1);
// 	}
// 	return (0);
// }

void	handle_non_operator_sequence(const char **input,
	t_tokenizer_state *state, char **type)
{
	const char	*start;
	size_t		length;

	start = *input;
	length = 0;
	while (**input && !is_space(**input) && !is_operator_char(**input)
		&& **input != '"' && **input != '\'')
	{
		(*input)++;
		length++;
	}
	state->token = (char *)ft_realloc(state->token,
			state->token_size + length + 1);
	if (!state->token)
	{
		error(REALLOC_FAIL, -1);
		return ;
	}
	ft_strlcat(state->token, start, state->token_size + length + 1);
	state->token_size += length;
	*type = classify_token(state->token);
}

void	handle_empty_strings(t_token *new_node, t_token **head, int *id)
{
	new_node = create_node((*id)++, "EMPTY_STRING", "");
	append_node(head, new_node);
}
