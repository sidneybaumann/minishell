/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   status.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/17 14:32:01 by sbaumann          #+#    #+#             */
/*   Updated: 2024/11/15 10:20:08 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	is_operator_char(char c)
{
	return (c == '|' || c == '&' || c == '>' || c == '<');
}

int	is_space(char c)
{
	return ((c >= 9 && c <= 13) || c == 32);
}

int	is_whitespace_only(const char *str)
{
	while (*str)
	{
		if (!is_space((unsigned char)*str))
			return (0);
		str++;
	}
	return (1);
}
