/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memset.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/23 16:24:00 by fsan-vic          #+#    #+#             */
/*   Updated: 2023/10/30 18:13:23 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memset(void *b, int c, size_t len)
{
	char	*tmp;

	tmp = b;
	while (len > 0)
	{
		*tmp = (unsigned char)c;
		tmp++;
		len--;
	}
	return (b);
}

// int main()
// {
// 	char str[100] = "Password est le mot de passe.";
// 	printf("Avant memset: %s\n", str);
// 	ft_memset(str, '*', 8 * sizeof(char));
// 	printf("Apres memset: %s\n", str);
// 	return 0;
// }
