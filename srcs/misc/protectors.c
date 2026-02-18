/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   protectors.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 14:08:13 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/18 18:42:12 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	protecc_the_fork(t_proc *proc)
{
	t_data	*data;

	data = get_data();
	if (data->fd_save_pipe[0] != -1)
		close(data->fd_save_pipe[0]);
	if (data->fd_save_pipe[1] != -1)
		close(data->fd_save_pipe[1]);
	if (proc->heredoc_fd[0] != -1)
		close(proc->heredoc_fd[0]);
	if (proc->heredoc_fd[1] != -1)
		close(proc->heredoc_fd[1]);
	close_remaining_pipes();
	cleanup_all();
}
