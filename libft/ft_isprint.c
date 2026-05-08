/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isprint.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/23 16:05:21 by fsan-vic          #+#    #+#             */
/*   Updated: 2023/11/07 11:18:41 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_isprint(int c)
{
	if (c >= 32 && c <= 126)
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

//     if (ft_isprint(c)) {
//         printf("Le caractère %c est affichable.\n", c);
//     } else {
//         printf("Le caractère %c n'est pas affichable.\n", c);
//     }

//     return 0;
// }
