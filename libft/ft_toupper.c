/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_toupper.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/25 14:25:26 by fsan-vic          #+#    #+#             */
/*   Updated: 2023/11/06 16:47:49 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_toupper(int c)
{
	if (c >= 'a' && c <= 'z')
	{
		return (c - 32);
	}
	else
	{
		return (c);
	}
}

// int main(int argc, char *argv[])
// {
//     if (argc < 2) {
//         printf("Usage: %s [Ajoutez une minuscule]\n", argv[0]);
//         return 1;
//     }

//     char c = argv[1][0];
// 	int result = ft_toupper(c);

//     if (result == c) {
//         printf("%c n'est pas une minuscule ou n'est pas convertible.\n", c);
//     } else {
//         printf("Le caractère converti en majuscule est : %c\n", result);
//     }

//     return 0;
// }
