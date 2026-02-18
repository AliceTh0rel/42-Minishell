/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_prompt.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/24 17:11:28 by althorel          #+#    #+#             */
/*   Updated: 2025/12/19 15:20:28 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	exit_end(int exit_status, char *s, int i)
{
	t_data	*data;

	data = get_data();
	if (i == 1)
		ft_printf(1, "exit\n");
	if (s != NULL)
		ft_printf(2, "minishell: exit: %s: numeric argument required\n", s);
	cleanup_all();
	data->exit_status = exit_status;
	exit(exit_status);
}
