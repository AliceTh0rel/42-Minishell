/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_utils_4.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 15:11:28 by ptricaud          #+#    #+#             */
/*   Updated: 2026/01/07 21:36:46 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	handle_single_proc(t_shell *sh, t_data *data)
{
	int	interrupted;

	setup_btin_redirs(sh, data);
	if (sh->stop)
	{
		fd_restore(sh->proc);
		is_hd_still_open(sh->proc);
		gc_mem(FULL_CLEAN, 0, NULL, GEN);
		return ;
	}
	interrupted = do_heredocs_single(sh, data);
	exec_single_proc(sh, interrupted);
	is_hd_still_open(sh->proc);
}

int	check_ac(int ac, char **av)
{
	t_data	*data;

	data = get_data();
	if (ac != 1)
	{
		data->exit_status = 127;
		return (ft_printf(1, "minishell : %s: No such file or directory",
				av[1]), 1);
	}
	return (0);
}
