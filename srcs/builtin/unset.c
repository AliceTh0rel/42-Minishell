/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: althorel <althorel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 19:30:18 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/18 12:06:30 by althorel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	ft_strlen_spec(char *str)
{
	int	i;

	i = 0;
	while (str[i] && str[i] != '=')
		i++;
	return (i);
}

static void	find_and_relink(t_evpn *env_curr, t_evpn **env, t_evpn *head)
{
	t_evpn	*next_node;

	next_node = env_curr->next;
	while ((*env))
	{
		if ((*env)->next == env_curr)
		{
			if (next_node)
				(*env)->next = next_node;
			else
				(*env)->next = NULL;
			gc_mem(FREE, 0, env_curr, ENV);
			*env = head;
			return ;
		}
		(*env) = (*env)->next;
	}
	*env = head;
}

void	relink_nodes(t_evpn *env_curr, t_evpn **env)
{
	t_evpn	*head;
	t_evpn	*next_node;

	head = (*env);
	next_node = env_curr->next;
	if (*env == env_curr)
	{
		*env = next_node;
		gc_mem(FREE, 0, env_curr, ENV);
		return ;
	}
	find_and_relink(env_curr, env, head);
}

void	ft_unset(t_evpn **env, char **args)
{
	int		i;
	t_evpn	*current;
	t_evpn	*next;
	t_data	*data;

	data = get_data();
	data->exit_status = 0;
	current = (*env);
	while (current)
	{
		i = 0;
		while (args[i])
		{
			if (ft_strncmp(args[i], current->var, ft_strlen_spec(args[i])) == 0)
			{
				next = current->next;
				relink_nodes(current, env);
				current = next;
				break ;
			}
			i++;
		}
		if (i == 0 || !args[i])
			current = current->next;
	}
}
