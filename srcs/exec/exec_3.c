/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_3.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 01:18:45 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/19 01:36:03 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	*alloc_pids_tab(int procsize)
{
	int	*pids;

	pids = gc_mem(MALLOC, sizeof(int) * (procsize + 1), NULL, GEN);
	ft_bzero_pid(pids, procsize);
	return (pids);
}

void	close_leftovers_child_hard_way(t_proc *proc)
{
	t_data	*data;

	data = get_data();
	if (proc->fd_save_redir[0] != -1)
		close(proc->fd_save_redir[0]);
	if (proc->heredoc_fd[0] != -1 && proc->proc_index != 0)
		close(proc->heredoc_fd[0]);
	if (proc->fd_save_redir[1] != -1)
		close(proc->fd_save_redir[1]);
	if (data->fd_save_pipe[0] != -1)
		close(data->fd_save_pipe[0]);
	if (data->fd_save_pipe[1] != -1)
		close(data->fd_save_pipe[1]);
}

void	close_leftovers_child(t_proc *proc, t_proc *all_procs)
{
	t_data	*data;
	t_proc	*tmp;

	data = get_data();
	if (proc->done_in)
	{
		if (proc->fd_save_redir[0] > 0)
			close(proc->fd_save_redir[0]);
	}
	else if (proc->done_out)
	{
		if (proc->fd_save_redir[1] != -1)
			close(proc->fd_save_redir[1]);
	}
	tmp = all_procs;
	while (tmp)
	{
		if (tmp != proc && tmp->heredoc_fd[0] != -1)
			close(tmp->heredoc_fd[0]);
		tmp = tmp->next;
	}
	if (data->fd_save_pipe[0] >= 0)
		close(data->fd_save_pipe[0]);
	if (data->fd_save_pipe[1] >= 0)
		close(data->fd_save_pipe[1]);
}

int	redirs_current_proc(t_token *tok, t_proc **proc)
{
	t_token	*tok_current_proc;
	int		proc_current;

	tok_current_proc = tok;
	proc_current = 0;
	while (tok_current_proc && (*proc)->proc_index > proc_current)
	{
		if (tok_current_proc->type == PIPE)
			proc_current++;
		tok_current_proc = tok_current_proc->next;
	}
	while (tok_current_proc && tok_current_proc->type != PIPE)
	{
		if ((switch_by_redirs_in(tok_current_proc, proc) == ERROR))
			return (ERROR);
		if (switch_by_redirs_out(tok_current_proc, proc) == ERROR)
			return (ERROR);
		tok_current_proc = tok_current_proc->next;
	}
	return (0);
}

int	find_pwdpath_index(char **env)
{
	int	i;
	int	found;

	found = 0;
	i = 0;
	while (env[i] && ft_strncmp(env[i], "PWD", 3) != 0)
	{
		i++;
		if (env[i] && ft_strncmp(env[i], "PWD", 3) == 0)
		{
			found = 1;
			break ;
		}
	}
	if (found)
		return (i);
	return (-1);
}
