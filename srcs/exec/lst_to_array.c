/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lst_to_array.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 00:23:38 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/19 00:23:57 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	**mc_tabsize(int size, t_evpn *env)
{
	char	**tab;
	int		i;

	i = 0;
	tab = gc_mem(MALLOC, sizeof(char *) * (size + 1), NULL, GEN);
	while (env)
	{
		tab[i] = gc_mem(MALLOC, ft_strlen(env->var) + 1, NULL, GEN);
		ft_strlcpy(tab[i], env->var, ft_strlen(env->var) + 1);
		i++;
		env = env->next;
	}
	tab[i] = NULL;
	return (tab);
}

char	**evpn_tab(t_evpn *env)
{
	int		size;
	char	**tab;

	size = ft_envsize(env);
	tab = mc_tabsize(size, env);
	return (tab);
}

int	go_exec(t_proc *proc, t_evpn *env, t_token *tok)
{
	t_data	*data;

	data = get_data();
	data->exit_status = execution_part(proc, env, tok);
	data->is_a_child = 0;
	return (data->exit_status);
}
