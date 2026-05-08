/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/30 09:22:35 by fsan-vic          #+#    #+#             */
/*   Updated: 2023/10/30 18:20:00 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strnstr(const char *haystack, const char *needle, size_t len)
{
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	if (needle[i] == 0)
	{
		return ((char *) haystack);
	}
	while (haystack[i] && i < len)
	{
		while (haystack[i + j] == needle[j] && haystack [i + j] && i + j < len)
		{
			j++;
			if (needle[j] == 0)
			{
				return ((char *) haystack + i);
			}
		}
		i++;
		j = 0;
	}
	return (0);
}

// int main(int argc, char *argv[])
// {
//     if (argc < 4)
//     {
//         printf("Usage: %s Entrez botte de foin et aiguille\n", argv[0]);
//         return 1;
//     }
//     const char *haystack = argv[1];
//     const char *needle = argv[2];
// 	size_t len = (size_t)atol(argv[3]);
//     char *result = ft_strnstr(haystack, needle, len);
//     if (result)
//     {
//         printf("Aiguille' '%s' trouvée : %p\n", needle, (void *)result);
//     }
//     else
//     {
//         printf("Aiguille '%s' pas trouvé dans la chaîne.\n", needle);
//     }
//     return 0;
// }
