/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_7.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 01:25:42 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/19 01:36:47 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	any_redirs_in_left(t_token *tok)
{
	if (tok)
		tok = tok->next;
	while (tok && tok->type != PIPE)
	{
		if (tok->type == REDIRECT_IN || tok->type == HEREDOC)
			return (1);
		tok = tok->next;
	}
	return (0);
}

int	what_redir_in_left(t_token *tok)
{
	if (tok)
		tok = tok->next;
	while (tok && tok->type != PIPE)
	{
		if (tok->type == HEREDOC)
			return (1);
		if (tok->type == REDIRECT_IN)
			return (2);
		tok = tok->next;
	}
	return (0);
}

int	check_redir_type(int redir_type, t_token *tok, int save, int fd)
{
	int	next_redir;

	if (!redir_type)
		return (PASSED);
	if (redir_type == 2 && any_redirs_in_left(tok))
	{
		close(save);
		return (PASSED);
	}
	else if (redir_type == 1 && any_redirs_in_left(tok))
	{
		next_redir = what_redir_in_left(tok);
		if (next_redir == 2)
			close(fd);
		return (PASSED);
	}
	return (1);
}

int	open_redir_in(int *redir_type, int *last_redir_fd, t_token *tok, int *save)
{
	*last_redir_fd = which_open(tok->next->value, SUB_IN);
	if (*last_redir_fd == -1)
		return (ERROR);
	*save = *last_redir_fd;
	*redir_type = 2;
	return (PASSED);
}

int	switch_by_redirs_in(t_token *tok, t_proc **proc)
{
	int	last_redir_fd;
	int	redir_type;
	int	save;

	redir_type = 0;
	save = -1;
	last_redir_fd = -1;
	if (tok->type == HEREDOC)
	{
		last_redir_fd = (*proc)->heredoc_fd[0];
		redir_type = 1;
	}
	else if (tok->type == REDIRECT_IN)
		if (open_redir_in(&redir_type, &last_redir_fd, tok, &save) == ERROR)
			return (ERROR);
	if (!check_redir_type(redir_type, tok, save, last_redir_fd))
		return (PASSED);
	else if (last_redir_fd != -1)
	{
		dup2(last_redir_fd, STDIN_FILENO);
		close(last_redir_fd);
	}
	return (PASSED);
}
