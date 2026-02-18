/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 15:01:53 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/19 15:18:53 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXEC_H
# define EXEC_H

# include "parsing.h"
# include <sys/stat.h>

# define ERROR -10
# define PASSED 0
# define INDEX_NOT_FOUND -1

int		execution_part(t_proc *proc, t_evpn *env, t_token *tok);
int		switch_by_redirs_in(t_token *tok, t_proc **proc);
int		switch_by_redirs_out(t_token *tok, t_proc **proc);
void	fd_restore(t_proc *proc);
char	**evpn_tab(t_evpn *env);
int		which_open(char *filename, int type);
void	close_remaining_pipes(void);
void	protecc_the_fork(t_proc *proc);
void	sigquit_handler(int signal);
void	sigint_handler(int signal);
t_evpn	*update_underscore_env(t_evpn **env, t_proc *proc);
void	setup_child_signals(void);
int		relative_or_absolute(t_proc *proc);
void	check_for_absolute_path(t_proc *proc, t_data *data);
void	use_pwd(t_path *path, t_proc *proc);
void	set_path_values(t_proc **proc, t_evpn *env);
int		find_pwdpath_index(char **env);
int		redirs_current_proc(t_token *tok, t_proc **proc);
void	close_leftovers_child(t_proc *proc, t_proc *all_procs);
void	close_leftovers_child_hard_way(t_proc *proc);
int		*alloc_pids_tab(int procsize);
void	all_pipes_distrib(int proc_index, t_proc *proc);
void	first_proc_manager(t_data *data, int j);
void	last_proc_manager(t_data *data, int proc_index, int j);
void	inbetween_proc_manager(t_data *data, int proc_index, int j);
void	init_path_values(t_path *path);
void	close_pipes_and_wait(int *pids);
void	manage_signals_left(t_data *data, int *pids, int *last_exit_status);
void	close_pipes(void);
void	update_and_free(int last_exit_status, int *pids);
void	ft_bzero_pid(void *s, size_t n);
int		**tab_for_pipes(int procsize, t_proc *proc, t_data *data);
int		switch_by_redirs_out(t_token *tok, t_proc **proc);
int		switch_tok_append(t_proc **proc, t_token *tok);
int		switch_tok_out(t_proc **proc, t_token *tok);
int		switch_by_redirs_in(t_token *tok, t_proc **proc);
int		open_redir_in(int *redir_type, int *last_redir_fd, t_token *tok,
			int *save);
int		check_redir_type(int redir_type, t_token *tok, int save, int fd);
int		what_redir_in_left(t_token *tok);
int		any_redirs_in_left(t_token *tok);
int		which_open(char *filename, int type);
int		open_output(char *filename, struct stat *st, int flags);
int		open_input(char *filename, struct stat *st);
int		fd_switches(t_proc **proc, int type, int mode);
void	fd_restore(t_proc *proc);
void	temp_join(t_proc *proc, int i, t_data *data);
int		fork_and_check(void);
void	check_for_relative_path(t_proc *proc);
void	pipex_routine_for_rel(t_proc *proc);
void	close_remaining_pipes(void);
int		find_path_index(char **env);

typedef enum s_optype
{
	SUB_IN,
	SUB_OUT,
	SUB_APPEND
}		t_optype;

#endif