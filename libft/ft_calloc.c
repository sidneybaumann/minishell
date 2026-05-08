/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/30 09:28:16 by fsan-vic          #+#    #+#             */
/*   Updated: 2023/11/07 10:40:36 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t count, size_t size)
{
	unsigned char	*tmp;
	size_t			i;

	i = 0;
	tmp = malloc(count * size);
	if (!tmp)
	{
		return (NULL);
	}
	while (i < count * size)
	{
		tmp[i] = 0;
		i++;
	}
	return (tmp);
}

// int main(int argc, char *argv[])
// {
//     if (argc < 3)
//     {
//         printf("Usage: %s [Ajouter un compteur et une taille]\n", argv[0]);
//         return 1;
//     }
//     size_t count = (size_t)atol(argv[1]);
//     size_t size = (size_t)atol(argv[2]);
//     size_t i;
//     unsigned char *tmp = ft_calloc(count, size);
//     if (!tmp)
//     {
//         printf("Allocation mémoire a échoué.\n");
//         return 1;
//     }
//     else
//     {
//         printf("Contenu du tableau : ");
//         printf("Le pointeur alloué pour ft_calloc est %p\n", (void *)tmp);
//         i = 0;
//         while (i < count * size)
//         {
//             printf("%u", tmp[i]);
//             i++;
//         }
//         printf("\n");
//         free(tmp);
//         return 0;
//     }
// }
