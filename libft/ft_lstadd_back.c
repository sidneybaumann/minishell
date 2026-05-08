/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_back.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/06 13:28:12 by fsan-vic          #+#    #+#             */
/*   Updated: 2023/11/06 15:31:40 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstadd_back(t_list **alst, t_list *new)
{
	t_list	*last;

	last = *alst;
	if (!alst || !new)
	{
		return ;
	}
	if (!*alst)
	{
		*alst = new;
		return ;
	}
	while (last->next)
	{
		last = last->next;
	}
	last->next = new;
}
