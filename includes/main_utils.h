/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_utils.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 15:04:50 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/19 15:17:27 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MAIN_UTILS_H
# define MAIN_UTILS_H

# include "parsing.h"

typedef struct s_shell
{
	char	*line;
	t_token	*tok;
	t_proc	*proc;
	t_evpn	*env;
	int		stop;
	int		bt_done;
}			t_shell;

char		*get_rainbow_prompt(void);
char		*get_token_name(t_token_type type);
int			is_a_btin(char **cmd_tab);
void		is_hd_still_open(t_proc *proc);
t_evpn		*update_underscore_env(t_evpn **env, t_proc *proc);
void		add_env_var(t_evpn **env, char *key, char *value);
t_evpn		*create_default_env(t_evpn **env);
void		update_env_var_spaces(t_evpn **env);
int			try_open_redir(t_token *tmp);
int			handle_redir_only(t_shell *sh, t_data *data);
int			setup_btin_redirs(t_shell *sh, t_data *data);
int			do_heredocs_single(t_shell *sh, t_data *data);
void		exec_single_proc(t_shell *sh, int interrupted);
void		do_heredocs_multi(t_shell *sh, t_data *data, t_proc *current);
void		handle_multi_proc(t_shell *sh, t_data *data);
void		handle_single_proc(t_shell *sh, t_data *data);
int			check_ac(int ac, char **av);

#endif