/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isascii.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/23 16:01:31 by fsan-vic          #+#    #+#             */
/*   Updated: 2023/11/07 11:15:24 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_isascii(int c)
{
	if (c >= 0 && c <= 127)
	{
		return (1);
	}
	else
	{
		return (0);
	}
}

// int main(int argc, char *argv[])
// {
//     if (argc < 2) {
//         printf("Usage: %s [Ajouter un caractere pour le tester]\n", argv[0]);
//         return 1;
//     }

//     char c = argv[1][0];

//     if (ft_isascii(c)) {
//         printf("Le caractère %c est dans le tableau ASCII.\n", c);
//     } else {
//         printf("Le caractère %c n'est pas dans le tableau ASCII.\n", c);
//     }

//     return 0;
// }
