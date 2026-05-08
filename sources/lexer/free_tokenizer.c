/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_tokenizer.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsan-vic <marvin@42lausanne.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 10:03:28 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/19 13:42:16 by fsan-vic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	free_and_nullify(char **ptr)
{
	if (*ptr)
	{
		free(*ptr);
		*ptr = NULL;
	}
}

void	free_token_list(t_token **head)
{
	t_token	*current;
	t_token	*next;

	if (!head || !*head)
		return ;
	current = *head;
	while (current)
	{
		next = current->next;
		if (current->content)
			free(current->content);
		free(current);
		current = next;
	}
	*head = NULL;
}

void	free_tokenizer_context(t_tokenizer_context *context)
{
	if (!context)
		return ;
	free_and_nullify(&context->type);
	free_and_nullify(&context->state.token);
	context->state.token_size = 0;
	free_token_list(context->head);
}

// void	free_tokenizer_context(t_tokenizer_context *context)
// {
// 	t_token	*current;
// 	t_token	*next;

// 	if (!context)
// 		return ;
// 	if (context->type)
// 	{
// 		free(context->type);
// 		context->type = NULL;
// 	}
// 	if (context->state.token)
// 	{
// 		free(context->state.token);
// 		context->state.token = NULL;
// 		context->state.token_size = 0;
// 	}
// 	if (!context->head || !*context->head)
// 		return ;
// 	current = *context->head;
// 	while (current)
// 	{
// 		next = current->next;
// 		if (current->content)
// 			free(current->content);
// 		free(current);
// 		current = next;
// 	}
// 	*context->head = NULL;
// }
