/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/25 15:45:02 by fsan-vic          #+#    #+#             */
/*   Updated: 2023/11/03 15:22:10 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strchr(const char *s, int c)
{
	int		i;
	char	copy;

	i = 0;
	copy = (char) c;
	while (s[i])
	{
		if (s[i] == copy)
		{
			return ((char *) &s[i]);
		}
		i++;
	}
	if (s[i] == copy)
	{
		return ((char *) &s[i]);
	}
	return (NULL);
}

// int main(int argc, char *argv[])
// {
//     if (argc < 3)
//     {
//         printf("Usage: %s Entrez un string et un caractère\n", argv[0]);
//         return 1;
//     }
//     char *s = argv[1];
//     char c = argv[2][0];
//     char *result = ft_strchr(s, c);
//     if (result)
//     {
//         printf("Le premier '%c' a été trouvé à : %p\n", c, (void *)result);
//     }
//     else
//     {
//         printf("Le char '%c' n'a pas été trouvé dans la chaîne.\n", c);
//     }
//     return 0;
// }
