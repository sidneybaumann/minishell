/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quote_management.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/17 14:31:48 by sbaumann          #+#    #+#             */
/*   Updated: 2024/11/29 16:20:32 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	is_quote(char c)
{
	return (c == '"' || c == '\'');
}

int	check_quotes(t_data *data)
{
	int	i;
	int	quotes;
	int	len;

	i = -1;
	quotes = DEFAULT;
	len = ft_strlen(data->user_input);
	while (++i < len)
		quotes = quote_status(quotes, data->user_input, i);
	if (quotes != DEFAULT)
		return (EXIT_SUCCESS);
	return (EXIT_FAILURE);
}

int	quote_status(int status, const char *str, int i)
{
	if (str[i] == '\'' && status == DEFAULT)
		status = SINGLE;
	else if (str[i] == '"' && status == DEFAULT)
		status = DOUBLE;
	else if (str[i] == '\'' && status == SINGLE)
		status = DEFAULT;
	else if (str[i] == '"' && (status == DOUBLE
			|| status == SINGLE_IN_DOUBLE))
		status = DEFAULT;
	else if (str[i] == '\'' && (status == DOUBLE
			|| status == SINGLE_IN_DOUBLE))
		status = SINGLE_IN_DOUBLE;
	return (status);
}

int	handle_quotes(t_data *data, t_expansion_ctx *ctx)
{
	if (**ctx->ptr == '\'' && !data->in_double_quotes)
	{
		data->in_single_quotes = !data->in_single_quotes;
		*(*ctx->write_ptr)++ = **ctx->ptr;
		(*ctx->ptr)++;
		return (1);
	}
	if (**ctx->ptr == '"' && !data->in_single_quotes)
	{
		data->in_double_quotes = !data->in_double_quotes;
		*(*ctx->write_ptr)++ = **ctx->ptr;
		(*ctx->ptr)++;
		return (1);
	}
	return (0);
}
