/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   convert_suite.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: althorel <althorel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 17:21:10 by althorel          #+#    #+#             */
/*   Updated: 2025/12/18 12:33:18 by althorel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	no_expand(char **s, char **new_line)
{
	*(*new_line)++ = '$';
		(*s)++;
}

void	question(char **s, char **new_line)
{
	t_data	*data;
	char	*status;

	data = get_data();
	status = gc_itoa(data->exit_status, GEN);
		*s += 2;
	while (*status)
		*(*new_line)++ = *status++;
}
