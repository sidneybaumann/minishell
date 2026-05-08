/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isalnum.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/23 15:52:34 by fsan-vic          #+#    #+#             */
/*   Updated: 2023/11/07 11:12:53 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_isalnum(int c)
{
	if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')
		|| (c >= '0' && c <= '9'))
	{
		return (1);
	}
	else
	{
		return (0);
	}
}

// int	ft_isalnum(int c);

// int	main(void)
// {
// 		printf("5 is alphanumeric %d\n", ft_isalnum('5'));
// 		printf("B is alphanumeric %d\n", ft_isalnum('B'));
// 		printf("& is not alphanumeric %d\n", ft_isalnum('&'));
// 		return (0);
// }
