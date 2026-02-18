/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 17:05:35 by althorel          #+#    #+#             */
/*   Updated: 2025/12/19 00:22:25 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
# define PARSING_H

# define MAX_PROCS 256

typedef struct s_evpn	t_evpn;

typedef enum e_token_type
{
	WORD,
	PIPE,
	REDIRECT_IN,
	REDIRECT_OUT,
	REDIRECT_APPEND,
	HEREDOC,
	FILENAME,
	DELIMITER,
}						t_token_type;

typedef struct s_token
{
	char				*value;
	int					passed;
	t_token_type		type;
	struct s_token		*next;
}						t_token;

typedef struct s_path
{
	int					ipwdpath;
	int					ipath;
	char				**cpy_env;
	char				**spath;
	char				*full_pwd_path;
	char				*full_path;
}						t_path;

typedef struct s_proc
{
	char				**cmd_tab;
	int					redin;
	int					redout;
	char				**infile;
	char				**outfile;
	int					proc_index;
	int					is_first;
	int					is_heredoc;
	int					fd_sub[2];
	int					fd_save_redir[2];
	int					pipefd[2];
	int					heredoc_fd[2];
	int					done_in;
	int					done_out;
	int					is_sp_in_expand;
	t_path				path;
	struct s_proc		*next;
	struct s_proc		*prev;
}						t_proc;

// lexing
t_token					*main_lexing(char *str, t_evpn *env);
char					**ft_split_shell(char *s);
void					init_token(char *str, t_token **token);
int						quote_check(char **s);
int						while_spe_char(char **s);
void					spe_char(char **s);
int						is_specchar(char c);
void					tab_quote(char **s);
int						find_type(char **s);
int						double_quote_check(char *s);
char					*next_or_empty(char **tab, int i);

// error
int						other_error(char **tab);
int						main_syntax_err(char **tab);
int						check_redir(char *s2);
int						check_heredoc(char *s1, char *s2);
int						check_redir_append(char *s1, char *s2);
int						check_pipe(char *s1, char *s2);
void					syntax_err(char *str, int status);

// expand
void					main_expand(t_token *token, t_evpn *env);
void					single_quote(char *sq, int *sflag, char *s, int *modif);
void					with_expand(t_evpn *env, int *len, char **s,
							int *modif);
void					close_quote(int *len, int *sflag, int *dflag,
							int *modif);
void					double_quote(char *dq, int *dflag, char *s, int *modif);
void					new_string(char *s, char *new_line, t_evpn *env);
int						check_expand(char *s);
void					when_expand(char **s, t_evpn *env, char **new_line);
int						len_expand(char *s, int len, t_evpn *env);
void					clean_tab_token(char **s, int new_len, t_evpn *env);
void					question(char **s, char **new_line);
void					no_expand(char **s, char **new_line);
t_token					*create_word_token(char *word, t_token *after);
int						token_has_unquoted_spaces(char *str);
void					clean_tab_token(char **s, int new_len, t_evpn *env);
void					find_new_len(char *s, int *len, t_evpn *env,
							int *modif);
int						check_expand(char *s);

// parsing
t_proc					*main_parsing(t_token **token, t_data **data);
int						ft_procsize_index(t_proc **proc, t_data **data);
int						is_a_btin(char **cmd_tab);
int						count_words_for_parsing(t_token *start);
int						count_redir_in(t_token *start);
int						count_redir_out(t_token *start);
t_proc					*ft_newproc(void);

// utils for parsing
void					parse_append_tok(t_token **it, int *i_out,
							t_proc **proc);
void					parse_redout_tok(t_proc **proc, int *i_out,
							t_token **it);
void					parse_redin_tok(t_proc **proc, int *i_in, t_token **it);
void					alloc_for_in_redir(int nb_in, t_proc **proc);
void					alloc_for_out_redir(int nb_out, t_proc **proc);

// array_to_struct
t_evpn					*tab_to_struct(char **envp);

// exec_test
int						go_exec(t_proc *proc, t_evpn *env, t_token *tok);

// misc
int						ft_isspace_n(char c);

void					print_nodes(t_proc *proc);

#endif