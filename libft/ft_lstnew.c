/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/06 11:41:49 by fsan-vic          #+#    #+#             */
/*   Updated: 2023/11/07 14:26:07 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstnew(void *content)
{
	t_list	*cell;

	cell = malloc(sizeof(t_list));
	if (!cell)
	{
		return (NULL);
	}
	cell -> content = content;
	cell -> next = NULL;
	return (cell);
}

// #include <stdio.h>

// int main(void)
// {
//     // Créez un maillon avec une chaîne de caractères
//     char *content = "Hello, World!";
//     t_list *new_node = ft_lstnew(content);

//     if (!new_node)
//     {
//         printf("Échec de l'allocation du maillon.\n");
//         return (1);
//     }

//     // Crée une liste et ajoutez le maillon
//     t_list *list = new_node;

//     // Parcourt la liste et affiche le contenu de chaque maillon
//     t_list *current = list;
//     int count = 1;
//     while (current)
//     {
//         printf("Maillon %d: %s\n", count, (char *)current->content);
//         current = current->next;
//         count++;
//     }

//     return (0);
// }
