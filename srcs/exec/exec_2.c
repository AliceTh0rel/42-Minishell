/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 01:17:09 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/19 01:35:33 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	set_path_values(t_proc **proc, t_evpn *env)
{
	init_path_values(&(*proc)->path);
	(*proc)->path.cpy_env = evpn_tab(env);
	(*proc)->path.ipath = find_path_index((*proc)->path.cpy_env);
	(*proc)->path.ipwdpath = find_pwdpath_index((*proc)->path.cpy_env);
	if ((*proc)->path.ipwdpath >= 0)
		(*proc)->path.full_pwd_path
			= (*proc)->path.cpy_env[(*proc)->path.ipwdpath]
			+ 5;
	if ((*proc)->path.ipath >= 0)
		(*proc)->path.full_path = (*proc)->path.cpy_env[(*proc)->path.ipath]
			+ 5;
}

void	use_pwd(t_path *path, t_proc *proc)
{
	int		i;
	int		len_pwd_string;
	t_data	*data;

	data = get_data();
	len_pwd_string = ft_strlen(path->full_pwd_path);
	i = 0;
	path->spath = gc_mem(MALLOC, sizeof(char *) * 2, NULL, GEN);
	path->spath[0] = gc_mem(MALLOC, (len_pwd_string + 1), NULL, GEN);
	while (path->spath[i])
	{
		temp_join(proc, i, data);
		i++;
	}
	data->path_unset = 1;
}

void	check_for_absolute_path(t_proc *proc, t_data *data)
{
	int	i;

	if (proc->path.full_path)
	{
		i = 0;
		proc->path.spath = gc_split(proc->path.full_path, ':', ENV);
		while (proc->path.spath[i])
		{
			temp_join(proc, i, data);
			i++;
		}
	}
	else if (proc->path.full_pwd_path)
		use_pwd(&(proc)->path, proc);
}

int	relative_or_absolute(t_proc *proc)
{
	t_data	*data;

	data = get_data();
	if (!proc->cmd_tab || !proc->cmd_tab[0] || proc->cmd_tab[0][0] == '\0')
		return (0);
	if (ft_strchr(proc->cmd_tab[0], '/'))
		check_for_relative_path(proc);
	check_for_absolute_path(proc, data);
	return (0);
}

void	setup_child_signals(void)
{
	get_data()->is_a_child = 1;
	signal(SIGINT, &sigint_handler);
	signal(SIGQUIT, SIG_DFL);
}
