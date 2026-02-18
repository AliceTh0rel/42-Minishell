/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_8.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 01:26:46 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/19 14:30:39 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	fd_restore(t_proc *proc)
{
	t_data	*data;

	data = get_data();
	if (proc->fd_save_redir[0] != -1)
	{
		dup2(proc->fd_save_redir[0], STDIN_FILENO);
		close(proc->fd_save_redir[0]);
	}
	if (proc->fd_save_redir[1] != -1)
	{
		dup2(proc->fd_save_redir[1], STDOUT_FILENO);
		close(proc->fd_save_redir[1]);
	}
	if (proc->fd_sub[0] >= 0)
	{
		dup2(data->fd_save_pipe[0], STDIN_FILENO);
		close(proc->fd_sub[0]);
	}
	if (proc->fd_sub[1] >= 0)
	{
		dup2(data->fd_save_pipe[1], STDOUT_FILENO);
		close(proc->fd_sub[1]);
	}
}

int	fd_switches(t_proc **proc, int type, int mode)
{
	t_data	*data;

	data = get_data();
	if (type == SUB_IN)
	{
		if (mode == 1 && !data->is_a_child)
			(*proc)->fd_save_redir[0] = dup(STDIN_FILENO);
		if ((*proc)->fd_sub[0] >= 0)
		{
			dup2((*proc)->fd_sub[0], STDIN_FILENO);
			close((*proc)->fd_sub[0]);
		}
	}
	else
	{
		if (mode == 3 && !data->is_a_child)
			(*proc)->fd_save_redir[1] = dup(STDOUT_FILENO);
		if ((*proc)->fd_sub[1] >= 0)
		{
			dup2((*proc)->fd_sub[1], STDOUT_FILENO);
			close((*proc)->fd_sub[1]);
		}
	}
	return (mode);
}

int	open_input(char *filename, struct stat *st)
{
	if (stat(filename, st) == -1)
	{
		ft_printf(2, "minishell: %s: No such file or directory\n", filename);
		return (-1);
	}
	if (S_ISDIR(st->st_mode))
	{
		ft_printf(2, "minishell: %s: Is a directory\n", filename);
		return (-1);
	}
	if (!(st->st_mode & S_IRUSR))
	{
		ft_printf(2, "minishell: %s: Permission denied\n", filename);
		get_data()->exit_status = 1;
		return (-1);
	}
	return (open(filename, O_RDONLY));
}

int	open_output(char *filename, struct stat *st, int flags)
{
	if (stat(filename, st) == -1)
		return (open(filename, flags, 0644));
	if (!(st->st_mode & S_IWUSR))
	{
		ft_printf(2, "minishell: %s: Permission denied\n", filename);
		return (ERROR);
	}
	if (S_ISDIR(st->st_mode))
	{
		ft_printf(2, "minishell: %s: Is a directory\n", filename);
		return (ERROR);
	}
	return (open(filename, flags, 0644));
}

int	which_open(char *filename, int type)
{
	struct stat	st;

	if (type == SUB_IN)
		return (open_input(filename, &st));
	if (type == SUB_APPEND)
		return (open_output(filename, &st, O_WRONLY | O_CREAT | O_APPEND));
	if (type == SUB_OUT)
		return (open_output(filename, &st, O_WRONLY | O_CREAT | O_TRUNC));
	return (-1);
}
