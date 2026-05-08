/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strncmp.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/01 11:11:20 by fsan-vic          #+#    #+#             */
/*   Updated: 2024/10/02 16:43:00 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <stddef.h>

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n && s1[i] == s2[i] && s1[i] && s2[i])
	{
		i++;
	}
	if (i == n)
	{
		return (0);
	}
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

// #include <stdio.h>
// int main(int argc, char *argv[])
// {
// 	if (argc != 4)
// 	{
// 		printf("Usage: %s [string1] [string2] [n]\n", argv[0]);
// 		return 1;
// 	}
// 	const char *s1 = argv[1];
// 	const char *s2 = argv[2];
// 	int n = ft_atoi(argv[3]);
// 	int result = ft_strncmp(s1, s2, n);
// 	if (result < 0)
// 	{
// 		printf("'%s' is less than '%s' for the first %d char.\n", s1, s2, n);
// 	}
// 	else if (result > 0) {
// 		printf("'%s' is greater than '%s' for the first %d char.\n", s1, s2, n);
// 	}
// 	else
// 	{
// 		printf("'%s' and '%s' are equal for the first %d char.\n", s1, s2, n);
// 	}
// 	return 0;
// }
