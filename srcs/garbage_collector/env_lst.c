/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_lst.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 11:40:31 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/18 21:22:29 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_envclear(t_evpn *env)
{
	if (!env)
		return ;
	gc_mem(FREE, 0, (env->var), ENV);
	if (env->next)
		ft_envclear(env->next);
	gc_mem(FREE, 0, (env), ENV);
	env = NULL;
}

t_evpn	*ft_env_new_mc(char	*var)
{
	t_evpn	*str;

	str = malloc(sizeof(t_evpn));
	if (!str)
		return (NULL);
	str->var = ft_strdup(var);
	if (!str->var)
	{
		free(str);
		return (NULL);
	}
	str->next = NULL;
	return (str);
}

t_evpn	*ft_env_new(char	*var)
{
	t_evpn	*str;

	str = gc_mem(MALLOC, sizeof(t_evpn), NULL, ENV);
	str->var = var;
	str->is_space_in_var = 0;
	str->next = NULL;
	return (str);
}

t_evpn	*ft_env_last(t_evpn *env)
{
	if (!env)
		return (NULL);
	while (env->next)
		env = env->next;
	return (env);
}

void	ft_env_add_back(t_evpn **env, t_evpn *new)
{
	t_evpn	*last;

	if (!env || !new)
		return ;
	if (!*env)
	{
		*env = new;
		return ;
	}
	last = ft_env_last(*env);
	last->next = new;
}
