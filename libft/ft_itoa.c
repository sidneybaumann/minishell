/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/01 15:15:36 by fsan-vic          #+#    #+#             */
/*   Updated: 2023/11/07 14:17:17 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int		int_length(long number);
char	*mem_allocation(int len);

char	*ft_itoa(int n)
{
	int		length;
	int		i;
	char	*result;
	long	number;

	number = n;
	length = int_length(number);
	result = mem_allocation(length +1);
	if (!result)
		return (NULL);
	if (number < 0)
	{
		result[0] = '-';
		number = -number;
	}
	else if (number == 0)
		result[0] = '0';
	i = length - 1;
	while (number != 0)
	{
		result[i--] = ((number % 10) + 48);
		number = number / 10;
	}
	result[length] = '\0';
	return (result);
}

char	*mem_allocation(int length)
{
	char	*tmp;

	tmp = malloc((length) * sizeof(char));
	if (!tmp)
	{
		return (NULL);
	}
	return (tmp);
}

int	int_length(long number)
{
	int	count;

	count = 1;
	if (number < 0)
	{
		count ++;
		number = -number;
	}
	while (number >= 10)
	{
		number /= 10;
		count++;
	}
	return (count);
}

// #include <stdio.h>

// int main(void)
// {
// 	int num;
// 	char *str;

// 	num = 12345;
// 	str = ft_itoa(num);

// 	if (str)
// 	{
// 		printf("La chaîne convertie est : %s\n", str);
// 		free(str);
// 		return (0);
// 	}
// 	else
// 	{
// 		printf("Erreur lors de l'allocation mémoire.\n");
// 		return (1);
// 	}
// }
