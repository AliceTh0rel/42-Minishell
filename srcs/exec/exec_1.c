/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_1.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 16:48:44 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/19 01:29:35 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	handle_cmd_not_found(t_proc *proc)
{
	t_data	*data;

	data = get_data();
	if (proc->cmd_tab)
	{
		if (data->path_unset)
			ft_printf(2, "minishell: %s: No such file or directory\n",
				proc->cmd_tab[0]);
		else
		{
			ft_printf(2, "minishell: %s: command not found\n",
				proc->cmd_tab[0]);
			cleanup_all();
			exit(127);
		}
		cleanup_all();
		exit(1);
	}
	cleanup_all();
	exit(127);
}

void	exec_builtin_or_cmd(t_proc *proc, t_evpn **env)
{
	int	btin;

	signal(SIGPIPE, SIG_IGN);
	btin = ft_btins(proc, env);
	if (btin)
	{
		proc->path.cpy_env = evpn_tab(*env);
		close_remaining_pipes();
		cleanup_all();
		exit(0);
	}
	if (!btin && !relative_or_absolute(proc))
		close_remaining_pipes();
	handle_cmd_not_found(proc);
}

void	child_process(t_proc *proc, t_evpn *env, t_token *tok, t_proc *all)
{
	setup_child_signals();
	if (get_data()->proc_size > 1)
		all_pipes_distrib(proc->proc_index, proc);
	if (redirs_current_proc(tok, &proc) == ERROR)
	{
		close_leftovers_child_hard_way(proc);
		cleanup_all();
		exit(1);
	}
	close_leftovers_child(proc, all);
	exec_builtin_or_cmd(proc, &env);
}

void	parent_process(int pid, int *pids)
{
	t_data	*data;

	data = get_data();
	data->is_a_child = 0;
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
	pids[data->pid_count] = pid;
	data->pid_count++;
}

int	execution_part(t_proc *proc, t_evpn *env, t_token *tok)
{
	int		pid;
	int		*pids;
	t_data	*data;
	t_proc	*all_procs;

	data = get_data();
	data->pid_count = 0;
	all_procs = proc;
	data->all_pipes = tab_for_pipes(data->proc_size, proc, data);
	pids = alloc_pids_tab(data->proc_size);
	while (proc)
	{
		set_path_values(&proc, env);
		env = update_underscore_env(&env, proc);
		pid = fork_and_check();
		if (pid == 0)
			child_process(proc, env, tok, all_procs);
		else
			parent_process(pid, pids);
		proc = proc->next;
	}
	close_pipes_and_wait(pids);
	return (data->exit_status);
}
