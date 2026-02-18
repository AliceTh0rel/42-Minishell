/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_lexing.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: althorel <althorel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 12:37:22 by althorel          #+#    #+#             */
/*   Updated: 2025/12/18 17:46:57 by althorel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_token	*remove_empty_tokens(t_token *token)
{
	t_token	*current;
	t_token	*prev;
	t_token	*tmp;

	current = token;
	prev = NULL;
	while (current)
	{
		if (!current->value || current->value[0] == '\0')
		{
			tmp = current->next;
			if (prev)
				prev->next = tmp;
			else
				token = tmp;
		current = tmp;
		}
		else
		{
			prev = current;
			current = current->next;
		}
	}
	return (token);
}

t_token	*main_lexing(char *str, t_evpn *env)
{
	t_token	*token;
	char	**tab;
	int		i;

	i = 0;
	token = NULL;
	tab = ft_split_shell(str);
	if (!tab || !tab[0])
		return (0);
	if (main_syntax_err(tab))
	{
		get_data()->exit_status = 2;
		return (NULL);
	}
	if (other_error(tab))
		return (NULL);
	while (tab[i])
	{
		init_token(gc_strdup(tab[i], GEN), &token);
		i++;
	}
	main_expand(token, env);
	token = remove_empty_tokens(token);
	return (token);
}
