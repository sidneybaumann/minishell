/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_builtin.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/06 10:29:27 by fsan-vic          #+#    #+#             */
/*   Updated: 2024/12/19 13:43:17 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	ft_accumulate_long(const char *str, long *result, int sign, int *error)
{
	int	digit;

	*result = 0;
	while (*str >= '0' && *str <= '9')
	{
		digit = *str - '0';
		if (sign == 1 && (*result > (LONG_MAX - digit) / 10))
		{
			*error = 1;
			*result = LONG_MAX;
			return (-1);
		}
		else if (sign == -1 && (*result > (LONG_MIN + digit) / -10))
		{
			*error = 1;
			*result = LONG_MIN;
			return (-1);
		}
		*result = *result * 10 + digit;
		str++;
	}
	return (0);
}

long	ft_atol(const char *str, int *error)
{
	long	result;
	int		sign;

	sign = 1;
	*error = 0;
	while (*str == ' ')
		str++;
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			sign = -1;
		str++;
	}
	if (ft_accumulate_long(str, &result, sign, error) == -1)
		return (result);
	while (*str >= '0' && *str <= '9')
		str++;
	if (*str != '\0')
	{
		*error = 1;
		return (0);
	}
	return (result * sign);
}

void	exit_builtin(t_command *command)
{
	const char	*arg;
	int			error;
	long		number;

	arg = command->argv[1];
	if (!arg)
	{
		printf("logout\n");
		exit(0);
	}
	number = ft_atol(arg, &error);
	if (error)
	{
		printf("logout\n");
		printf("bash: exit: %s: numeric argument required\n",
			command->argv[1]);
		exit(255);
	}
	printf("logout\n");
	exit((int)(number % 256));
}
