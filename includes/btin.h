/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   btin.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 17:00:13 by althorel          #+#    #+#             */
/*   Updated: 2025/12/19 15:22:15 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BTIN_H
# define BTIN_H

// declaration pour éviter l'inclusion circulaire
typedef struct s_proc	t_proc;

typedef struct s_evpn
{
	char				*var;
	int					is_space_in_var;
	struct s_evpn		*next;
}						t_evpn;

// lst functions for evpn structs
t_evpn					*ft_env_new(char *content);
void					ft_env_add_back(t_evpn **env, t_evpn *new);
t_evpn					*ft_env_last(t_evpn *env);
void					ft_envclear(t_evpn *env);
int						ft_envsize(t_evpn *env);
t_evpn					*ft_env_new_mc(char *content);

// test cmds
int						ft_btins(t_proc *proc, t_evpn **env);

// export
void					ft_export(t_evpn **envp, char **args);
void					update_env_var_spaces(t_evpn **env);
char					*remove_export(char *line);
int						check_alnum(char *str);
void					search_and_replace(t_evpn **envp, char *args,
							int index);
int						check_first_letter(char c);
int						var_doublon(t_evpn *envp, char *args);

// env
void					ft_env(t_evpn *envp);

// unset
void					ft_unset(t_evpn **env, char **args);

// cd
int						ft_cd(char *path, t_evpn **env);

// echo
int						ft_echo(char **tab);

// pwd
int						ft_pwd(void);

// exit
void					ft_exit(char **cmd_tab);

// exit and error
void					exit_end(int exit_status, char *s, int i);

// signal
void					set_signal_action(void);
void					sigint_handler(int signal);

// errors
void					err_msg_exp(char *cmd, char *msg, char *arg);

#endif