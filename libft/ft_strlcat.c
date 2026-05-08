/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/24 16:36:01 by fsan-vic          #+#    #+#             */
/*   Updated: 2024/08/22 17:13:50 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcat(char *dst, const char *src, size_t n)
{
	size_t	dest_len;
	size_t	src_len;

	dest_len = 0;
	while (dst[dest_len] != '\0' && dest_len < n)
		dest_len++;
	src_len = dest_len;
	if (n > 0)
	{
		while (src[dest_len - src_len] != '\0' && dest_len < n - 1)
		{
			dst[dest_len] = src[dest_len - src_len];
			dest_len++;
		}
	}
	if (src_len < n)
		dst[dest_len] = '\0';
	return (src_len + ft_strlen(src));
}

// int main(int argc, char *argv[])
// {
//     if (argc < 4) {
//         printf("Usage: %s Entrez 2 strings et une taille\n", argv[0]);
//         return 1;
//     }
//     char *dest = argv[1];
//     const char *src = argv[2];
//     size_t size = (size_t)strtoul(argv[3], NULL, 10);
//     size_t result = ft_strlcat(dest, src, size);
//     printf("Résultat de ft_strlcat : %zu\n", result);
//     printf("Chaîne de destination mise à src_lenour : %s\n", dest);
//     return 0;
// }
