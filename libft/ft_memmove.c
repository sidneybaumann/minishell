/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/24 12:47:02 by fsan-vic          #+#    #+#             */
/*   Updated: 2023/11/03 15:36:53 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memmove(void *dst, const void *src, size_t len)
{
	char	*tmp_src;
	char	*tmp_dst;

	tmp_src = (char *) src;
	tmp_dst = (char *) dst;
	if (tmp_dst < tmp_src)
	{
		while (len-- > 0)
		{
			*(tmp_dst++) = *(tmp_src++);
		}
	}
	else if (tmp_dst > tmp_src)
	{
		tmp_src += len;
		tmp_dst += len;
		while (len-- > 0)
		{
			*(--tmp_dst) = *(--tmp_src);
		}
	}
	return (dst);
}
