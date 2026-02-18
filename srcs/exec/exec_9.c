/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_9.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 01:28:36 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/19 01:30:35 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	close_remaining_pipes(void)
{
	t_data	*data;
	int		i;
	int		j;

	i = 0;
	data = get_data();
	if (data->all_pipes)
	{
		while (data->all_pipes[i])
		{
			j = 0;
			while (data->all_pipes[i][j])
			{
				if (data->all_pipes[i][j] != -1)
					close(data->all_pipes[i][j]);
				j++;
			}
			i++;
		}
	}
}

void	pipex_routine_for_rel(t_proc *proc)
{
	t_data	*data;

	data = get_data();
	if (ft_strchr(proc->cmd_tab[0], '/'))
	{
		if (access(proc->cmd_tab[0], X_OK) == 0)
		{
			close(data->fd_save_pipe[0]);
			close(data->fd_save_pipe[1]);
			execve(proc->cmd_tab[0], proc->cmd_tab, proc->path.cpy_env);
			perror("execve: fail.");
			cleanup_all();
			exit(127);
		}
	}
}

void	check_for_relative_path(t_proc *proc)
{
	struct stat	st;

	if (!proc->cmd_tab || !proc->cmd_tab[0])
		return ;
	if (stat(proc->cmd_tab[0], &st) == -1)
	{
		ft_printf(2, "minishell: %s: No such file or directory\n",
			proc->cmd_tab[0]);
		cleanup_all();
		exit(127);
	}
	if (S_ISDIR(st.st_mode))
	{
		ft_printf(2, "minishell: %s: Is a directory\n", proc->cmd_tab[0]);
		cleanup_all();
		exit(126);
	}
	if (access(proc->cmd_tab[0], X_OK) == -1)
	{
		ft_printf(2, "minishell: %s: Permission denied\n", proc->cmd_tab[0]);
		cleanup_all();
		exit(126);
	}
	if (proc->cmd_tab)
		pipex_routine_for_rel(proc);
}

int	fork_and_check(void)
{
	int		pid;
	t_data	*data;

	data = get_data();
	pid = fork();
	if (pid == -1)
	{
		perror("pipe:");
		close_remaining_pipes();
		if (data->fd_save_pipe[0] >= 0)
			close(data->fd_save_pipe[0]);
		if (data->fd_save_pipe[1] >= 0)
			close(data->fd_save_pipe[1]);
		cleanup_all();
		exit(0);
	}
	return (pid);
}

void	temp_join(t_proc *proc, int i, t_data *data)
{
	char	*temp;
	char	*full_path;

	full_path = NULL;
	temp = gc_strjoin(proc->path.spath[i], "/", GEN);
	if (proc->cmd_tab)
		full_path = gc_strjoin(temp, proc->cmd_tab[0], GEN);
	if (full_path)
	{
		if (access(full_path, X_OK) == 0)
		{
			close(data->fd_save_pipe[0]);
			close(data->fd_save_pipe[1]);
			execve(full_path, proc->cmd_tab, proc->path.cpy_env);
			perror("execve: fail.");
			cleanup_all();
			data->exit_status = 0;
			exit(0);
		}
	}
}
