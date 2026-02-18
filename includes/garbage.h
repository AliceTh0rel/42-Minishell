/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   garbage.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 11:55:22 by althorel          #+#    #+#             */
/*   Updated: 2025/12/18 21:59:29 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GARBAGE_H
# define GARBAGE_H

# include "btin.h"

typedef struct s_proc	t_proc;

typedef enum e_mem
{
	MALLOC,
	FREE,
	FULL_CLEAN,
}						t_mem;

typedef enum e_label
{
	GEN,
	ENV
}						t_label;

typedef struct s_garbage
{
	void				*ptr;
	t_label				label;
	struct s_garbage	*next;
}						t_garbage;

typedef struct s_data
{
	t_garbage			*garbage;
	int					path_unset;
	int					default_env_set;
	int					cd_done;
	int					pid_count;
	int					pipe_count;
	int					fd_save_pipe[2];
	int					proc_size;
	int					**all_pipes;
	int					exit_status;
	int					is_a_child;
	int					heredoc_fd[2];
	int					expanded_var_has_space;
	int					i;
}						t_data;

// gc_stuff
void					*gc_mem(t_mem type, size_t size, void *ptr,
							t_label label);
void					cleanup_all(void);

// s_data
void					init_data(t_data *data);
t_data					*get_data(void);

// libft functions fit for gc
char					*gc_substr(char const *s, unsigned int start,
							size_t len, t_label label);
char					*gc_strdup(const char *s, t_label label);
char					*gc_strjoin(char const *s1, char const *s2,
							t_label label);
char					**gc_split(char const *s, char c, t_label label);
char					*gc_itoa(int n, t_label label);
int						ft_envsize(t_evpn *env);

#endif