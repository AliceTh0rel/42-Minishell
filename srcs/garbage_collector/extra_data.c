/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   extra_data.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/18 15:45:16 by althorel          #+#    #+#             */
/*   Updated: 2025/12/18 21:59:15 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	init_data(t_data *data)
{
	data->garbage = NULL;
	data->pipe_count = 0;
	data->fd_save_pipe[0] = -1;
	data->fd_save_pipe[1] = -1;
	data->heredoc_fd[0] = -1;
	data->heredoc_fd[1] = -1;
	data->proc_size = 0;
	data->path_unset = 0;
	data->default_env_set = 0;
	data->cd_done = 0;
	data->i = 0;
}

t_data	*get_data(void)
{
	static t_data	data;

	return (&data);
}

void	cleanup_all(void)
{
	close(get_data()->fd_save_pipe[0]);
	close(get_data()->fd_save_pipe[1]);
	gc_mem(FULL_CLEAN, 0, NULL, GEN);
	gc_mem(FULL_CLEAN, 0, NULL, ENV);
}
