/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: althorel <althorel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 14:15:49 by althorel          #+#    #+#             */
/*   Updated: 2025/12/17 22:38:46 by althorel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_pwd(void)
{
	char	pwd[1024];
	char	*err;
	char	*err1;
	char	*err2;
	t_data	*data;

	data = get_data();
	err = "pwd: error retrieving current directory: Permission denied";
	err1 = "pwd: error retrieving current directory: getcwd: ";
	err2 = "cannot access parent directories: No such file or directory";
	if (getcwd(pwd, sizeof(pwd)) == NULL)
	{
		if (errno == EACCES)
			ft_printf(2, "%s\n", err);
		if (errno == ENOENT)
			ft_printf(2, "%s%s\n", err1, err2);
		else
			perror("getcwd");
		data->exit_status = 1;
		return (data->exit_status);
	}
	ft_printf(1, "%s\n", pwd);
	data->exit_status = 0;
	return (data->exit_status);
}
