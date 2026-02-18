/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: althorel <althorel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 11:42:04 by althorel          #+#    #+#             */
/*   Updated: 2025/12/18 11:56:35 by althorel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	update_pwd(char *new_pwd, char *old_pwd, t_evpn **env)
{
	t_evpn	*current;
	char	*tmp;

	if (!env || !*env)
		return ;
	current = *env;
	while (current)
	{
		if (ft_strncmp(current->var, "PWD=", 4) == 0)
		{
			gc_mem(FREE, 0, current->var, ENV);
			tmp = ft_strjoin("PWD=", new_pwd);
			current->var = gc_strdup(tmp, ENV);
			free(tmp);
		}
		if (ft_strncmp(current->var, "OLDPWD=", 7) == 0)
		{
			gc_mem(FREE, 0, current->var, ENV);
			tmp = ft_strjoin("OLDPWD=", old_pwd);
			current->var = gc_strdup(tmp, ENV);
			free(tmp);
		}
		current = current->next;
	}
}

static char	*get_env_value(t_evpn *env, const char *key)
{
	int	key_len;

	key_len = ft_strlen(key);
	while (env)
	{
		if (!ft_strncmp(env->var, key, key_len) && env->var[key_len] == '=')
			return (env->var + key_len + 1);
		env = env->next;
	}
	return (NULL);
}

void	print_errno(void)
{
	char	*err1;
	char	*err2;

	err1 = "chdir: error retrieving current directory: getcwd: ";
	err2 = "cannot access parent directories: No such file or directory";
	ft_printf(2, "%s%s\n", err1, err2);
}

int	handle_oldpwd_and_home(char *old_pwd, char **path, t_evpn *env)
{
	char	*home;

	if (getcwd(old_pwd, 1024) == NULL)
	{
		if (errno == ENOENT)
		{
			print_errno();
			ft_strlcpy(old_pwd, "", 1);
		}
		if (errno == EACCES)
			ft_printf(2, "cd: %s: Permission denied\n", path);
	}
	if (!(*path) || (*path)[0] == '\0')
	{
		home = get_env_value(env, "HOME");
		if (!home)
		{
			ft_printf(2, "cd: HOME not set\n");
			return (1);
		}
		*path = home;
	}
	return (0);
}

int	ft_cd(char *path, t_evpn **env)
{
	char	new_pwd[1024];
	char	old_pwd[1024];
	t_data	*data;

	data = get_data();
	if (handle_oldpwd_and_home(old_pwd, &path, *env))
	{
		data->exit_status = 1;
		return (data->exit_status);
	}
	if (chdir(path) == -1)
	{
		perror("cd");
		data->exit_status = 1;
		return (data->exit_status);
	}
	if (getcwd(new_pwd, sizeof(new_pwd)) == NULL)
	{
		data->exit_status = 1;
		return (data->exit_status);
	}
	update_pwd(new_pwd, old_pwd, env);
	data->exit_status = 0;
	return (0);
}
