/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_utils_3.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 15:09:53 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/19 15:13:11 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	setup_btin_redirs(t_shell *sh, t_data *data)
{
	t_token	*tmp;

	if (!is_a_btin(sh->proc->cmd_tab))
		return (0);
	tmp = sh->tok;
	while (tmp && tmp->type != PIPE)
	{
		if (switch_by_redirs_in(tmp, &sh->proc) == ERROR)
		{
			sh->stop = 1;
			data->exit_status = 1;
			break ;
		}
		if (switch_by_redirs_out(tmp, &sh->proc) == ERROR)
		{
			sh->stop = 1;
			data->exit_status = 1;
			break ;
		}
		tmp = tmp->next;
	}
	sh->bt_done = 1;
	return (1);
}

int	do_heredocs_single(t_shell *sh, t_data *data)
{
	int	interrupted;

	interrupted = 0;
	if (!heredoc_spotted_curr_proc(&sh->proc, &sh->tok))
		return (0);
	data->i = 0;
	while (data->i < sh->proc->is_heredoc)
	{
		do_heredoc(sh->proc, sh->tok, sh->proc, sh->env);
		if (data->exit_status == 130)
			interrupted = 1;
		data->i++;
		if (sh->proc->is_heredoc != data->i)
			close(sh->proc->heredoc_fd[0]);
		if (interrupted)
			break ;
	}
	return (interrupted);
}

void	exec_single_proc(t_shell *sh, int interrupted)
{
	int	test;

	sh->env = update_underscore_env(&sh->env, sh->proc);
	test = ft_btins(sh->proc, &sh->env);
	if (!test && !sh->bt_done && sh->proc->cmd_tab && !interrupted)
	{
		go_exec(sh->proc, sh->env, sh->tok);
		fd_restore(sh->proc);
	}
	if (sh->bt_done)
		fd_restore(sh->proc);
}

void	do_heredocs_multi(t_shell *sh, t_data *data, t_proc *current)
{
	if (!heredoc_spotted_curr_proc(&current, &sh->tok))
		return ;
	data->i = 0;
	while (data->i < current->is_heredoc)
	{
		do_heredoc(current, sh->tok, sh->proc, sh->env);
		if (data->exit_status == 130)
			break ;
		data->i++;
		if (current->is_heredoc != data->i)
			close(current->heredoc_fd[0]);
	}
}

void	handle_multi_proc(t_shell *sh, t_data *data)
{
	t_proc	*current;

	if (!sh->proc)
		return ;
	current = sh->proc;
	while (current)
	{
		do_heredocs_multi(sh, data, current);
		if (data->exit_status == 130)
			break ;
		current = current->next;
	}
	if (data->exit_status != 130)
		go_exec(sh->proc, sh->env, sh->tok);
	fd_restore(sh->proc);
}
