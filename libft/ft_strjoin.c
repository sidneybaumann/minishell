/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/01 11:32:45 by fsan-vic          #+#    #+#             */
/*   Updated: 2023/11/01 14:58:19 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strjoin(const char *s1, const char *s2)
{
	char	*s3;
	size_t	size;
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	size = ft_strlen(s1) + ft_strlen(s2);
	s3 = (char *) malloc((size + 1) * sizeof(char));
	if (!s3)
	{
		return (NULL);
	}
	while (s1[i])
	{
		s3[j++] = s1[i++];
	}
	i = 0;
	while (s2[i])
	{
		s3[j++] = s2[i++];
	}
	s3[j] = 0;
	return (s3);
}
