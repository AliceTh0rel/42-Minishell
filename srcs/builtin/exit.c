/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: althorel <althorel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/24 12:23:48 by althorel          #+#    #+#             */
/*   Updated: 2025/12/18 17:05:39 by althorel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_atol_check(char *str)
{
	long	result;
	int		sign;

	result = 0;
	sign = 1;
	if (*str == '+' || *str == '-')
	{
		if (*str == '-')
			sign = -1;
		str++;
	}
	while (*str >= '0' && *str <= '9')
	{
		result = result * 10 + *str - '0';
		if ((sign == 1 && result > INT_MAX)
			|| (sign == -1 && - result < INT_MIN))
			return (0);
		str++;
	}
	return (1);
}

int	is_numeric_exit_arg(char *s)
{
	int	i;

	i = 0;
	if (!s || !*s)
		return (0);
	if (s[i] == '+' || s[i] == '-')
		i++;
	if (!s[i])
		return (0);
	while (s[i])
	{
		if (!ft_isdigit(s[i]))
			return (0);
		i++;
	}
	return (1);
}

int	check_arg(char **cmd_tab)
{
	if (!cmd_tab[1])
		return (0);
	if (!is_numeric_exit_arg(cmd_tab[1]))
		return (1);
	if (cmd_tab[2])
		return (2);
	if (!ft_atol_check(cmd_tab[1]))
		return (1);
	return (0);
}

void	ft_exit(char **cmd_tab)
{
	int		flag;
	t_data	*data;

	data = get_data();
	flag = check_arg(cmd_tab);
	if (flag == 0 || flag == 1)
	{
		if (flag == 1 || (cmd_tab[1] && (cmd_tab[1]) == 0))
			exit_end(2, cmd_tab[1], 1);
		else
		{
			if (!cmd_tab[1])
				exit_end(data->exit_status, NULL, 1);
			else
				exit_end(ft_atoi(cmd_tab[1]) % 256, NULL, 1);
		}
	}
	if (flag == 2)
	{
		ft_printf(2, "exit: too many arguments\n");
		data->exit_status = 1;
		return ;
	}
	data->exit_status = 0;
	return ;
}
