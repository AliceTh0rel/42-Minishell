/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/20 17:01:21 by althorel          #+#    #+#             */
/*   Updated: 2025/12/19 15:19:55 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*read_and_parse(t_shell *sh, t_data *data, t_evpn *env)
{
	sh->stop = 0;
	sh->bt_done = 0;
	sh->env = env;
	set_signal_action();
	dup2(data->fd_save_pipe[0], STDIN_FILENO);
	sh->line = readline(get_rainbow_prompt());
	if (!sh->line)
		return (NULL);
	if (*sh->line)
		add_history(sh->line);
	sh->tok = main_lexing(sh->line, sh->env);
	sh->proc = main_parsing(&sh->tok, &data);
	return (sh->line);
}

void	end_program(void)
{
	ft_printf(1, "exit\n");
	cleanup_all();
	rl_clear_history();
}

t_evpn	*protected_env_allocate(t_evpn **env, char **envp)
{
	(*env) = tab_to_struct(envp);
	if (!envp || !envp[0] || ft_envsize(*env) <= 2)
		(*env) = create_default_env(env);
	return (*env);
}

void	global_fds(void)
{
	t_data	*data;

	data = get_data();
	data->fd_save_pipe[1] = dup(STDOUT_FILENO);
	data->fd_save_pipe[0] = dup(STDIN_FILENO);
}

int	main(int ac, char **av, char **envp)
{
	t_shell	sh;
	t_data	*data;
	t_evpn	*env;

	data = get_data();
	init_data(data);
	if (check_ac(ac, av))
		return (data->exit_status);
	global_fds();
	protected_env_allocate(&env, envp);
	while (read_and_parse(&sh, data, env))
	{
		env = sh.env;
		if (handle_redir_only(&sh, data))
			continue ;
		if (sh.proc && data->proc_size == 1)
			handle_single_proc(&sh, data);
		else if (sh.proc && data->proc_size > 1)
		{
			handle_multi_proc(&sh, data);
			is_hd_still_open(sh.proc);
		}
		free(sh.line);
	}
	return (end_program(), data->exit_status);
}
