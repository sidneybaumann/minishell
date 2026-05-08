/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/30 09:25:24 by fsan-vic          #+#    #+#             */
/*   Updated: 2023/10/30 18:16:40 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strdup(const char *s1)
{
	char	*dest;
	size_t	i;

	i = 0;
	while (s1[i] != 0)
	{
		i++;
	}
	dest = (char *) malloc(i + 1);
	if (!dest)
	{
		return (NULL);
	}
	i = 0;
	while (s1[i])
	{
		dest[i] = s1[i];
		i++;
	}
	dest[i] = 0;
	return (dest);
}

// #include <stdio.h>
// #include <stdlib.h>
//
// int main(int argc, char *argv[])
// {
//     if (argc < 2) {
//         printf("Usage: %s [Ajouter un string pour le tester]\n", argv[0]);
//         return 1;
//     }
// 	const char *s1 = argv[1];
// 	char *dest = ft_strdup(s1);
// 	if (!dest) {
//         printf("Alloction mémoire a échouée.\n");
//         return 1;
//     }
// 	else
// 	{
//     	printf("Le string de base est %s\n", s1);
// 		printf("Le string dans la mémoire est %s\n", dest);
// 		free (dest);
// 		return 0;
// 	}
// }
