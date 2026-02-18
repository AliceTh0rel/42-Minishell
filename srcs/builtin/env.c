/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: althorel <althorel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 19:33:10 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/17 22:22:54 by althorel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_env(t_evpn *env)
{
	t_data	*data;

	data = get_data();
	while (env)
	{
		ft_printf(STDOUT_FILENO, "%s\n", env->var);
		env = env->next;
	}
	data->exit_status = 0;
	return ;
}
