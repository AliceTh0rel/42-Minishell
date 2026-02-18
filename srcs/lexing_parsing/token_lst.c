/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_lst.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 16:54:21 by althorel          #+#    #+#             */
/*   Updated: 2025/11/20 15:16:16 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	find_type(char **s)
{
	if (ft_strncmp(*s, ">>", 2) == 0)
		return (4);
	if (ft_strncmp(*s, "<<", 2) == 0)
		return (5);
	if (ft_strncmp(*s, "|", 1) == 0)
		return (1);
	if (ft_strncmp(*s, "<", 1) == 0)
		return (2);
	if (ft_strncmp(*s, ">", 1) == 0)
		return (3);
	return (0);
}

t_token	*lstlast(t_token *lst)
{
	if (!lst)
		return (NULL);
	while (lst->next)
		lst = lst->next;
	return (lst);
}

void	init_token(char *str, t_token **token)
{
	t_token	*node;
	t_token	*last_node;

	if (!token)
		return ;
	node = gc_mem(MALLOC, sizeof(t_token), NULL, GEN);
	if (!node)
		return ;
	node->next = NULL;
	node->type = find_type(&str);
	node->value = str;
	if (!(*token))
		*token = node;
	else
	{
		last_node = lstlast(*token);
		last_node->next = node;
	}
}
