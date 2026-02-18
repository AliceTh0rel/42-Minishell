/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_5.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 01:22:47 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/19 01:36:21 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	update_and_free(int last_exit_status, int *pids)
{
	t_data	*data;

	data = get_data();
	data->exit_status = last_exit_status;
	gc_mem(FREE, 0, pids, GEN);
	gc_mem(FREE, 0, data->all_pipes, GEN);
}

void	close_pipes(void)
{
	int		j;
	t_data	*data;

	j = 0;
	data = get_data();
	while (j < data->proc_size - 1)
	{
		if (data->all_pipes[j][0] >= 0)
			close(data->all_pipes[j][0]);
		if (data->all_pipes[j][1] >= 0)
			close(data->all_pipes[j][1]);
		j++;
	}
}

void	manage_signals_left(t_data *data, int *pids, int *last_exit_status)
{
	int	j;
	int	flag_print;
	int	status;

	status = 0;
	flag_print = 0;
	j = 0;
	while (j < data->pid_count)
	{
		waitpid(pids[j], &status, 0);
		if (WIFEXITED(status))
			*last_exit_status = WEXITSTATUS(status);
		else if (WIFSIGNALED(status))
			*last_exit_status = 128 + WTERMSIG(status);
		if (!flag_print)
		{
			if (WIFSIGNALED(status) && (WTERMSIG(status) == SIGINT))
				write(1, "\n", 1);
			if (WTERMSIG(status) == SIGQUIT)
				ft_printf(1, "Quit (core dumped)\n");
			flag_print = 1;
		}
		j++;
	}
}

void	close_pipes_and_wait(int *pids)
{
	int		j;
	t_data	*data;
	int		last_exit_status;
	int		flag_print;

	flag_print = 0;
	last_exit_status = 0;
	data = get_data();
	close_pipes();
	j = 0;
	manage_signals_left(data, pids, &last_exit_status);
	update_and_free(last_exit_status, pids);
}

void	init_path_values(t_path *path)
{
	path->cpy_env = NULL;
	path->full_path = NULL;
	path->ipath = -1;
	path->spath = NULL;
	path->ipwdpath = -1;
}
