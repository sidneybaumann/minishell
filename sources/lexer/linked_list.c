/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   linked_list.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/17 14:35:09 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/19 13:42:19 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

t_token	*create_node(int id, const char *type, const char *content)
{
	t_token	*new_node;

	new_node = (t_token *)malloc(sizeof(t_token));
	if (!new_node)
	{
		error(MALLOC_FAIL, -1);
		return (NULL);
	}
	new_node->id = id;
	new_node->type = ft_strdup(type);
	if (!new_node->type)
	{
		free(new_node);
		error(STRDUP_FAIL, -1);
		return (NULL);
	}
	new_node->content = ft_strdup(content);
	if (!new_node->content)
	{
		free(new_node);
		return (NULL);
	}
	new_node->prev = NULL;
	new_node->next = NULL;
	return (new_node);
}

void	append_node(t_token **head, t_token *new_node)
{
	t_token	*current;

	if (*head == NULL)
		*head = new_node;
	else
	{
		current = *head;
		while (current->next != NULL)
			current = current->next;
		current->next = new_node;
		new_node->prev = current;
	}
}
