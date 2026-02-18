/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_10.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 01:29:36 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/19 01:29:45 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	find_path_index(char **env)
{
	int	i;
	int	found;

	found = 0;
	i = 0;
	while (env[i] && ft_strncmp(env[i], "PATH", 4) != 0)
	{
		i++;
		if (env[i] && ft_strncmp(env[i], "PATH", 4) == 0)
		{
			found = 1;
			break ;
		}
	}
	if (found)
		return (i);
	return (-1);
}
