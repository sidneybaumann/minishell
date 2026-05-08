/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tolower.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/25 14:34:19 by fsan-vic          #+#    #+#             */
/*   Updated: 2023/11/01 11:16:54 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_tolower(int c)
{
	if (c >= 'A' && c <= 'Z')
	{
		return (c + 32);
	}
	else
	{
		return (c);
	}
}

// int main(int argc, char *argv[])
// {
//     if (argc < 2) {
//         printf("Usage: %s [Ajoutez une majuscule]\n", argv[0]);
//         return 1;
//     }

//     char c = argv[1][0];
// 	int result = ft_tolower(c);

//     if (result == c) {
//         printf("%c n'est pas une majuscule ou n'est pas convertible.\n", c);
//     } else {
//         printf("Le caractère converti en minuscule est : %c\n", result);
//     }

//     return 0;
// }
