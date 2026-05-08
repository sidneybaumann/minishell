/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isdigit.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/23 13:54:37 by fsan-vic          #+#    #+#             */
/*   Updated: 2023/11/07 11:17:22 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_isdigit(int c)
{
	if (c >= '0' && c <= '9')
	{
		return (1);
	}
	return (0);
}

// int main(int argc, char *argv[])
// {
//     if (argc < 2) {
//         printf("Usage: %s [Ajouter un caractère pour le tester]\n", argv[0]);
//         return 1;
//     }

//     char c = argv[1][0];

//     if (ft_isdigit(c)) {
//         printf("Le caractère %c est un chiffre.\n", c);
//     } else {
//         printf("Le caractère %c n'est pas un chiffre.\n", c);
//     }

//     return 0;
// }
