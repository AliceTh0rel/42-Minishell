/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   err_msg.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: althorel <althorel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/18 15:39:03 by althorel          #+#    #+#             */
/*   Updated: 2025/12/18 15:39:25 by althorel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	err_msg_exp(char *cmd, char *msg, char *arg)
{
	if (cmd)
	{
		ft_printf(1, "minishell: ");
		ft_printf(1, "%s", cmd);
		ft_printf(1, ": ");
	}
	ft_printf(1, "'%s': %s\n", arg, msg);
}
