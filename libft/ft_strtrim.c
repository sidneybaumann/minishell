/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/03 14:31:10 by fsan-vic          #+#    #+#             */
/*   Updated: 2023/11/03 14:39:46 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static char	*new_str(const char *s1, size_t start, size_t len);
int			to_trim(const char *set, char c);

char	*ft_strtrim(const char *s1, const char *set)
{
	size_t	i;
	size_t	j;

	i = 0;
	j = ft_strlen(s1) -1;
	if (ft_strlen(s1) == 0)
	{
		return (ft_strdup(""));
	}
	while (to_trim(set, s1[i]))
	{
		i++;
	}
	while (to_trim(set, s1[j]))
	{
		j--;
	}
	return (new_str(s1, i, j - (i - 1)));
}

static char	*new_str(const char *s1, size_t start, size_t len)
{
	char	*str;
	size_t	i;

	if (len <= 0 || start >= ft_strlen(s1))
	{
		return (ft_strdup(""));
	}
	str = ft_calloc(len + 1, sizeof(char));
	if (!str)
	{
		return (NULL);
	}
	i = 0;
	while (i < len)
	{
		str[i] = s1 [start + i];
		i++;
	}
	return (str);
}

int	to_trim(const char *set, char c)
{
	int	i;

	i = 0;
	while (set[i])
	{
		if (c == set [i])
		{
			return (1);
		}
		i++;
	}
	return (0);
}
