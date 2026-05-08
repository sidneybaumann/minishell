/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/17 14:35:03 by sbaumann          #+#    #+#             */
/*   Updated: 2024/12/17 09:12:24 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	initialize_context(t_tokenizer_context *context, t_token **head)
{
	context->id = 0;
	context->type = NULL;
	context->head = head;
	context->state.token = (char *)malloc(1);
	if (context->state.token == NULL)
	{
		error(MALLOC_FAIL, -1);
		return ;
	}
	context->state.token[0] = '\0';
	context->state.token_size = 0;
}

void	initialize_data(t_data *data, char **env)
{
	char	*initial_last_arg;

	data->token = NULL;
	data->user_input = NULL;
	data->more_input = NULL;
	data->in_double_quotes = 0;
	data->in_single_quotes = 0;
	data->env = get_env(env);
	data->pwd = getcwd(NULL, 0);
	data->oldpwd = NULL;
	initial_last_arg = my_getenv(data, "_");
	if (initial_last_arg)
		data->last_arg = ft_strdup(initial_last_arg);
	else
		data->last_arg = ft_strdup("");
	data->has_redirection = 0;
	data->has_pipe = 0;
	data->cmd = NULL;
	data->exported_vars = NULL;
}
