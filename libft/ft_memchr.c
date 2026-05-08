/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/30 16:29:15 by fsan-vic          #+#    #+#             */
/*   Updated: 2023/10/30 18:39:35 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memchr(const void *s, int c, size_t n)
{
	unsigned char	*str;
	unsigned char	copy;
	size_t			i;

	str = (unsigned char *) s;
	copy = (unsigned char) c;
	i = 0;
	while (i < n)
	{
		if (str[i] == copy)
		{
			return ((void *) &str[i]);
		}
		i++;
	}
	return (NULL);
}
