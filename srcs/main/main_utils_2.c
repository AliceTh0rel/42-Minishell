/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_utils_2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 15:08:11 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/19 15:12:58 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	add_env_var(t_evpn **env, char *key, char *value)
{
	char	*full_var;
	char	*args[3];

	full_var = gc_strjoin(key, "=", ENV);
	full_var = gc_strjoin(full_var, value, ENV);
	args[0] = "export";
	args[1] = full_var;
	args[2] = NULL;
	ft_export(env, args);
}

t_evpn	*create_default_env(t_evpn **env)
{
	char	pwd[1024];
	t_data	*data;

	getcwd(pwd, 1024);
	data = get_data();
	add_env_var(env, "SHLVL", "1");
	add_env_var(env, "PWD", pwd);
	add_env_var(env, "_", "/usr/bin");
	add_env_var(env, "PATH", "/usr/bin");
	add_env_var(env, "OLDPWD", "");
	data->default_env_set = 1;
	return (*env);
}

void	update_env_var_spaces(t_evpn **env)
{
	int		i;
	t_evpn	*tmp;

	tmp = *env;
	while (tmp)
	{
		i = 0;
		while (tmp->var[i])
		{
			if (ft_isspace(tmp->var[i]))
				tmp->is_space_in_var = 1;
			i++;
		}
		tmp = tmp->next;
	}
}

int	try_open_redir(t_token *tmp)
{
	int	fd;

	fd = -1;
	if (tmp->type == REDIRECT_OUT)
		fd = which_open(tmp->next->value, SUB_OUT);
	else if (tmp->type == REDIRECT_APPEND)
		fd = which_open(tmp->next->value, SUB_APPEND);
	else if (tmp->type == REDIRECT_IN)
		fd = which_open(tmp->next->value, SUB_IN);
	if (fd >= 0)
		close(fd);
	return (fd);
}

int	handle_redir_only(t_shell *sh, t_data *data)
{
	t_token	*tmp;
	int		redir_error;

	if (!sh->proc || sh->proc->cmd_tab || (!sh->proc->redin
			&& !sh->proc->redout))
		return (0);
	tmp = sh->tok;
	redir_error = 0;
	while (tmp)
	{
		if (tmp->type >= REDIRECT_IN && tmp->type <= REDIRECT_APPEND)
			if (try_open_redir(tmp) < 0)
				redir_error = 1;
		tmp = tmp->next;
	}
	if (redir_error)
		data->exit_status = 1;
	free(sh->line);
	return (1);
}
