/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: althorel <althorel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 14:20:51 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/18 15:47:36 by althorel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_evpn	*tab_to_struct(char **envp)
{
	t_evpn	*env;
	t_evpn	*curr;
	int		j;

	j = 1;
	if (!envp || !envp[0])
		return (NULL);
	env = ft_env_new(gc_strdup(envp[0], ENV));
	while (envp[j])
	{
		curr = ft_env_new(gc_strdup(envp[j], ENV));
		if (!curr)
		{
			ft_envclear(env);
			return (NULL);
		}
		ft_env_add_back(&env, curr);
		j++;
	}
	return (env);
}

int	ft_btins(t_proc *proc, t_evpn **env)
{
	if (proc->cmd_tab)
	{
		if (ft_strncmp(proc->cmd_tab[0], "export", 7) == 0
			&& ft_isspace_n(proc->cmd_tab[0][6]))
			return (ft_export(env, proc->cmd_tab), 1);
		else if (ft_strncmp(proc->cmd_tab[0], "env", 4) == 0
			&& ft_isspace_n(proc->cmd_tab[0][3]))
			return (ft_env(*env), 1);
		else if (ft_strncmp(proc->cmd_tab[0], "unset", 5) == 0
			&& ft_isspace_n(proc->cmd_tab[0][5]))
			return (ft_unset(env, proc->cmd_tab), 1);
		else if (ft_strncmp(proc->cmd_tab[0], "echo", 5) == 0
			&& ft_isspace_n(proc->cmd_tab[0][4]))
			return (ft_echo(proc->cmd_tab), 1);
		else if (ft_strncmp(proc->cmd_tab[0], "pwd", 4) == 0
			&& ft_isspace_n(proc->cmd_tab[0][3]))
			return (ft_pwd(), 1);
		else if (ft_strncmp(proc->cmd_tab[0], "cd", 3) == 0
			&& ft_isspace_n(proc->cmd_tab[0][2]))
			return (ft_cd(proc->cmd_tab[1], env), 1);
		else if (ft_strncmp(proc->cmd_tab[0], "exit", 5) == 0
			&& ft_isspace_n(proc->cmd_tab[0][4]))
			return (ft_exit(proc->cmd_tab), 1);
	}
	return (0);
}

int	ft_envsize(t_evpn *env)
{
	int	count;

	count = 0;
	while (env)
	{
		env = env->next;
		count++;
	}
	return (count);
}
