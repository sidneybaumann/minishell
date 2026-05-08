/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isalpha.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/23 13:21:06 by fsan-vic          #+#    #+#             */
/*   Updated: 2023/11/07 11:14:44 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_isalpha(int c)
{
	if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))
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
//         printf("Usage: %s [Ajouter un caractère pour le tester]\n", argv[0]);
//         return 1;
//     }

//     char c = argv[1][0];

//     if (ft_isalpha(c)) {
//         printf("Le caractère %c est dans l'alphabet.\n", c);
//     } else {
//         printf("Le caractère %c n'est pas dans l'alphabet.\n", c);
//     }

//     return 0;
// }
