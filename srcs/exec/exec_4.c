/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_4.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 01:20:47 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/19 01:36:08 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	inbetween_proc_manager(t_data *data, int proc_index, int j)
{
	if (proc_index > 0)
	{
		close(data->all_pipes[proc_index - 1][1]);
		dup2(data->all_pipes[proc_index - 1][0], STDIN_FILENO);
		close(data->all_pipes[proc_index - 1][0]);
	}
	close(data->all_pipes[proc_index][0]);
	dup2(data->all_pipes[proc_index][1], STDOUT_FILENO);
	close(data->all_pipes[proc_index][1]);
	while (j < proc_index - 1)
	{
		close(data->all_pipes[j][0]);
		close(data->all_pipes[j][1]);
		j++;
	}
	j = proc_index + 1;
	while (j < data->proc_size - 1)
	{
		close(data->all_pipes[j][0]);
		close(data->all_pipes[j][1]);
		j++;
	}
}

void	last_proc_manager(t_data *data, int proc_index, int j)
{
	close(data->all_pipes[proc_index - 1][1]);
	dup2(data->all_pipes[proc_index - 1][0], STDIN_FILENO);
	close(data->all_pipes[proc_index - 1][0]);
	dup2(data->fd_save_pipe[1], STDOUT_FILENO);
	while (j < proc_index - 1)
	{
		close(data->all_pipes[j][0]);
		close(data->all_pipes[j][1]);
		j++;
	}
}

void	first_proc_manager(t_data *data, int j)
{
	close(data->all_pipes[0][0]);
	dup2(data->all_pipes[0][1], STDOUT_FILENO);
	close(data->all_pipes[0][1]);
	while (j < data->proc_size - 1)
	{
		close(data->all_pipes[j][0]);
		close(data->all_pipes[j][1]);
		j++;
	}
}

void	all_pipes_distrib(int proc_index, t_proc *proc)
{
	t_data	*data;

	data = get_data();
	if (!proc->cmd_tab)
		return ;
	if (proc_index == 0)
		first_proc_manager(data, 1);
	else if (proc_index == data->proc_size - 1)
		last_proc_manager(data, proc_index, 0);
	else
		inbetween_proc_manager(data, proc_index, 0);
}
