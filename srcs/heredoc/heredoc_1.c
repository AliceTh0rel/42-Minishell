/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_1.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 15:54:36 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/19 00:04:54 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	write_heredoc_line(char *line, t_proc *proc, t_evpn *env, int exp_flag)
{
	char	*expanded;
	int		dq;
	int		sq;

	dq = 0;
	sq = 0;
	if (exp_flag == 0 && ft_strchr(line, '$'))
	{
		expanded = expand_heredoc_line(line, env, dq, sq);
		free(line);
		write(proc->heredoc_fd[1], expanded, ft_strlen(expanded));
	}
	else
	{
		write(proc->heredoc_fd[1], line, ft_strlen(line));
		free(line);
	}
	write(proc->heredoc_fd[1], "\n", 1);
}

void	big_time_heredoc_in_child(t_proc *proc, t_token *tok, t_proc *all_procs,
		t_evpn *env)
{
	char	*line_heredoc;
	int		exp_flag;
	char	*str;

	str = "minishell: warning: here-document delimited by end-of-file (wanted";
	signal(SIGINT, &sigint_heredoc);
	exp_flag = check_if_expand(find_delim_ag(proc, tok));
	while (1)
	{
		line_heredoc = readline("heredoc>");
		if (!line_heredoc)
		{
			ft_printf(2, "%s '%s')\n", str, rem_quo(find_delim_ag(proc, tok)));
			break ;
		}
		if (look_for_delim(line_heredoc, tok, proc))
		{
			free(line_heredoc);
			break ;
		}
		write_heredoc_line(line_heredoc, proc, env, exp_flag);
	}
	heredoc_restore(all_procs);
	cleanup_all();
	exit(0);
}

void	init_heredoc_pipe(t_proc *current_proc)
{
	pipe(current_proc->heredoc_fd);
	get_data()->heredoc_fd[0] = current_proc->heredoc_fd[0];
	get_data()->heredoc_fd[1] = current_proc->heredoc_fd[1];
}

void	handle_heredoc_status(int status)
{
	int	last_exit_status;

	if (WIFEXITED(status))
		last_exit_status = WEXITSTATUS(status);
	else if (WIFSIGNALED(status))
		last_exit_status = 128 + WTERMSIG(status);
	else
		last_exit_status = 0;
	close(get_data()->heredoc_fd[1]);
	get_data()->heredoc_fd[0] = -1;
	get_data()->heredoc_fd[1] = -1;
	get_data()->exit_status = last_exit_status;
}

void	do_heredoc(t_proc *current_proc, t_token *tok, t_proc *all_procs,
		t_evpn *env)
{
	int	pid;
	int	status;

	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
	init_heredoc_pipe(current_proc);
	pid = fork();
	if (pid < 0)
	{
		perror("pipe:");
		protecc_the_fork(current_proc);
	}
	if (pid == 0)
	{
		signal(SIGINT, &sigint_heredoc);
		big_time_heredoc_in_child(current_proc, tok, all_procs, env);
	}
	waitpid(pid, &status, 0);
	handle_heredoc_status(status);
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_IGN);
}
