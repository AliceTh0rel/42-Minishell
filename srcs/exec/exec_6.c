/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_6.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 01:24:10 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/19 14:21:49 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	switch_tok_out(t_proc **proc, t_token *tok)
{
	int	done;

	done = 0;
	if ((*proc)->fd_sub[1] < 0)
	{
		(*proc)->fd_sub[1] = which_open(tok->next->value, SUB_OUT);
		if ((*proc)->fd_sub[1] == ERROR)
			return (ERROR);
		done = fd_switches(proc, SUB_OUT, 3);
	}
	else
	{
		if ((*proc)->fd_sub[1] >= 0)
			close((*proc)->fd_sub[1]);
		(*proc)->fd_sub[1] = which_open(tok->next->value, SUB_OUT);
		if ((*proc)->fd_sub[1] == ERROR)
			return (ERROR);
		done = fd_switches(proc, SUB_OUT, 4);
	}
	return (done);
}

int	switch_tok_append(t_proc **proc, t_token *tok)
{
	int	done;

	done = 0;
	if ((*proc)->fd_sub[1] < 0)
	{
		(*proc)->fd_sub[1] = which_open(tok->next->value, SUB_APPEND);
		if ((*proc)->fd_sub[1] == ERROR)
			return (ERROR);
		done = fd_switches(proc, SUB_APPEND, 3);
	}
	else
	{
		if ((*proc)->fd_sub[1] >= 0)
			close((*proc)->fd_sub[1]);
		(*proc)->fd_sub[1] = which_open(tok->next->value, SUB_APPEND);
		if ((*proc)->fd_sub[1] == ERROR)
			return (ERROR);
		done = fd_switches(proc, SUB_APPEND, 4);
	}
	return (done);
}

int	switch_by_redirs_out(t_token *tok, t_proc **proc)
{
	int	done;

	done = 0;
	if (tok->type == REDIRECT_OUT)
		done = switch_tok_out(proc, tok);
	if (tok->type == REDIRECT_APPEND)
		done = switch_tok_append(proc, tok);
	return (done);
}

int	**tab_for_pipes(int procsize, t_proc *proc, t_data *data)
{
	int	k;

	k = 0;
	data->all_pipes = gc_mem(MALLOC, ((procsize) * sizeof(int *)), NULL, GEN);
	while (k < procsize - 1)
	{
		data->all_pipes[k] = gc_mem(MALLOC, (sizeof(int) * 3), NULL, GEN);
		data->all_pipes[k][0] = -1;
		data->all_pipes[k][1] = -1;
		data->all_pipes[k][2] = 0;
		k++;
	}
	k = 0;
	while (proc && proc->next)
	{
		pipe(proc->pipefd);
		data->all_pipes[k][0] = proc->pipefd[0];
		data->all_pipes[k][1] = proc->pipefd[1];
		proc = proc->next;
		k++;
	}
	data->all_pipes[procsize - 1] = NULL;
	return (data->all_pipes);
}

void	ft_bzero_pid(void *s, size_t n)
{
	char	*temp;

	temp = (char *)s;
	while (n--)
		temp[n] = -1;
}
