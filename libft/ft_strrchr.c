/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/25 16:22:31 by fsan-vic          #+#    #+#             */
/*   Updated: 2023/10/30 18:21:07 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strrchr(const char *s, int c)
{
	int		i;
	char	copy;
	char	*result;

	i = 0;
	copy = (char) c;
	result = NULL;
	while (s[i])
	{
		if (s[i] == copy)
		{
			result = ((char *) &s[i]);
		}
		i++;
	}
	if (s[i] == copy)
	{
		result = ((char *) &s[i]);
	}
	return (result);
}

// int main(int argc, char *argv[])
// {
//     if (argc < 3)
//     {
//         printf("Usage: %s Entrer un string et un caractère\n", argv[0]);
//         return 1;
//     }
//     char *s = argv[1];
//     char c = argv[2][0];
//     char *result = ft_strrchr(s, c);
//     if (result)
//     {
//         printf("'%c' a été trouvé à l'adresse : %p\n", c, (void *)result);
//     }
//     else
//     {
//         printf("'%c' n'a pas été trouvé dans la chaîne.\n", c);
//     }
//     return 0;
// }
