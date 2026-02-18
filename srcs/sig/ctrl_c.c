/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ctrl_c.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 12:10:42 by althorel          #+#    #+#             */
/*   Updated: 2025/12/18 21:27:50 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	sigint_handler(int signal)
{
	t_data	*data;

	data = get_data();
	if (data->is_a_child)
		return ;
	if (signal == SIGINT)
	{
		data->exit_status = 130;
		ft_printf(1, "\n");
		rl_on_new_line();
		rl_replace_line("", 0);
		rl_redisplay();
	}
}

void	sigint_heredoc(int sig)
{
	(void)sig;
	ft_printf(1, "\n");
	get_data()->exit_status = 130;
	close(get_data()->heredoc_fd[0]);
	close(get_data()->heredoc_fd[1]);
	cleanup_all();
	exit(130);
}
