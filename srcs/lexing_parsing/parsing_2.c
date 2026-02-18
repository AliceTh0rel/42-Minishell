/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/18 21:36:32 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/18 21:40:26 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_proc	*ft_newproc(void)
{
	t_proc	*proc;

	proc = gc_mem(MALLOC, sizeof(t_proc), NULL, GEN);
	proc->cmd_tab = NULL;
	proc->redin = 0;
	proc->redout = 0;
	proc->infile = NULL;
	proc->outfile = NULL;
	proc->next = NULL;
	proc->prev = NULL;
	proc->is_first = 0;
	proc->fd_sub[0] = -1;
	proc->fd_sub[1] = -1;
	proc->fd_save_redir[0] = -1;
	proc->fd_save_redir[1] = -1;
	proc->pipefd[0] = -1;
	proc->pipefd[1] = -1;
	proc->heredoc_fd[0] = -1;
	proc->heredoc_fd[1] = -1;
	proc->done_in = 0;
	proc->done_out = 0;
	proc->proc_index = 0;
	proc->is_heredoc = 0;
	proc->is_sp_in_expand = 0;
	return (proc);
}

int	ft_procsize_index(t_proc **proc, t_data **data)
{
	int		i;
	t_proc	*save;

	save = (*proc);
	i = 0;
	while ((*proc))
	{
		(*proc)->proc_index = i;
		(*proc) = (*proc)->next;
		i++;
	}
	(*data)->pipe_count = i - 1;
	(*data)->proc_size = i;
	(*proc) = save;
	return (i);
}

int	count_words_for_parsing(t_token *start)
{
	int		count;
	t_token	*tmp;

	count = 0;
	tmp = start;
	while (tmp && tmp->type != PIPE)
	{
		if (tmp->type == WORD)
			count++;
		tmp = tmp->next;
	}
	return (count);
}

int	count_redir_in(t_token *start)
{
	int		count;
	t_token	*tmp;

	count = 0;
	tmp = start;
	while (tmp && tmp->type != PIPE)
	{
		if (tmp->type == REDIRECT_IN && tmp->next)
			count++;
		tmp = tmp->next;
	}
	return (count);
}

int	count_redir_out(t_token *start)
{
	int		count;
	t_token	*tmp;

	count = 0;
	tmp = start;
	while (tmp && tmp->type != PIPE)
	{
		if (tmp->type == REDIRECT_OUT && tmp->next)
			count++;
		tmp = tmp->next;
	}
	return (count);
}
