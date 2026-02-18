/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 16:22:42 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/19 00:04:04 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HEREDOC_H
# define HEREDOC_H

typedef struct s_expand
{
	char	*result;
	int		i;
	int		j;
	int		dq;
	int		sq;
}			t_expand;

int		heredoc_spotted_curr_proc(t_proc **proc, t_token **tok);
void	do_heredoc(t_proc *proc, t_token *tok, t_proc *all_procs, t_evpn *env);
int		check_if_expand(char *s);
char	*modif_delim(char *s);
char	*expand_heredoc_line(char *line, t_evpn *env, int dq, int sq);
void	sigint_heredoc(int sig);
char	*find_delim_ag(t_proc *proc, t_token *tok);
char	*rem_quo(char *s);
int		look_for_delim(char *line, t_token *tok, t_proc *proc);
void	heredoc_restore(t_proc *all_procs);
void	skip_var_name(char *line, int *i);
void	handle_quote_char(char *line, t_expand *e);

#endif