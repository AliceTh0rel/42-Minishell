/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 11:15:07 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/19 00:25:01 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	ft_strlen_spec(char *str)
{
	int	i;

	i = 0;
	while (str[i] && str[i] != '=')
		i++;
	return (i);
}

void	add_var(t_evpn **env, char *args)
{
	t_evpn	*new;
	int		nopass;
	int		len;

	nopass = var_doublon(*env, args);
	len = ft_strlen(args);
	if (ft_strlen_spec(args) < len)
	{
		if (!nopass)
		{
			new = ft_env_new(gc_strdup(args, ENV));
			ft_env_add_back(env, new);
		}
		else
			search_and_replace(env, args, nopass);
	}
}

int	var_doublon(t_evpn *envp, char *args)
{
	int	i;

	i = 0;
	while (envp)
	{
		if (ft_strncmp(args, envp->var, ft_strlen_spec(args)) == 0)
			return (i);
		envp = envp->next;
		i++;
	}
	return (0);
}

int	all_checks_exp(char *arg)
{
	int	len;

	len = ft_strlen(arg);
	if (!check_first_letter(arg[0]))
	{
		ft_printf(2, "minishell: export: '%s': not a valid identifier\n", arg);
		return (0);
	}
	if (!check_alnum(arg))
	{
		ft_printf(2, "minishell: export: '%s': not a valid identifier\n", arg);
		return (0);
	}
	return (1);
}

void	ft_export(t_evpn **envp, char **args)
{
	int		i;
	int		status;
	t_data	*data;

	status = 0;
	data = get_data();
	i = 1;
	while (args[i])
	{
		if (all_checks_exp(args[i]))
		{
			add_var(envp, args[i]);
			i++;
		}
		else
		{
			status = 1;
			i++;
		}
	}
	update_env_var_spaces(envp);
	data->exit_status = status;
}
