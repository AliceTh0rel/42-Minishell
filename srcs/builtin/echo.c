/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: althorel <althorel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 15:28:53 by althorel          #+#    #+#             */
/*   Updated: 2025/12/08 11:39:40 by althorel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	check_flag(char *s)
{
	int	i;

	i = 0;
	if (!s)
		return (1);
	if (s[i] != '-')
		return (1);
	i++;
	if (!s[i])
		return (1);
	while (s[i])
	{
		if (s[i] != 'n')
			return (1);
		i++;
	}	
	return (0);
}

void	do_echo(char **tab, int *i)
{
	int	flag;

	flag = 0;
	while (tab[*(i)] && check_flag(tab[*(i)]) == 0)
	{
		flag = 1;
		(*i)++;
	}
	while (tab[*(i)])
	{
		ft_printf(1, "%s", tab[*(i)]);
		if (tab[*(i) + 1] != NULL)
			ft_printf(1, " ");
		(*i)++;
	}
	if (!flag)
		ft_printf(1, "\n");
}

int	ft_echo(char **tab)
{
	int		i;
	t_data	*data;

	data = get_data();
	i = 0;
	if (!tab[++i])
	{
		data->exit_status = 0;
		return (ft_printf(1, "\n"));
	}
	do_echo(tab, &i);
	data->exit_status = 0;
	return (0);
}
