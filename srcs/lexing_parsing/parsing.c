/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/18 18:55:32 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/18 21:43:15 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	fill_redirs(t_token **start, t_proc *proc)
{
	int		i_in;
	int		i_out;
	int		nb_in;
	int		nb_out;
	t_token	*it;

	i_in = 0;
	i_out = 0;
	nb_in = count_redir_in(*start);
	nb_out = count_redir_out(*start);
	it = (*start);
	alloc_for_in_redir(nb_in, &proc);
	alloc_for_out_redir(nb_out, &proc);
	while (it && it->type != PIPE)
	{
		if (it->type == REDIRECT_IN && it->next)
			parse_redin_tok(&proc, &i_in, &it);
		else if (it->type == REDIRECT_OUT && it->next)
			parse_redout_tok(&proc, &i_out, &it);
		else if (it->type == REDIRECT_APPEND && it->next)
			parse_append_tok(&it, &i_out, &proc);
		it = it->next;
	}
}

static void	fill_cmd(t_token *start, t_proc *proc)
{
	int		nw;
	int		i;
	t_token	*it;

	nw = count_words_for_parsing(start);
	i = 0;
	it = start;
	if (nw == 0)
	{
		proc->cmd_tab = NULL;
		return ;
	}
	proc->cmd_tab = gc_mem(MALLOC, (nw + 1) * sizeof(char *), NULL, GEN);
	if (!proc->cmd_tab)
		return ;
	proc->cmd_tab[nw] = NULL;
	while (it && it->type != PIPE)
	{
		if (it->type == WORD && it->value)
			proc->cmd_tab[i++] = it->value;
		it = it->next;
	}
}

void	is_heredoc_token(t_token **tok)
{
	t_token	*cur;

	cur = (*tok);
	while (cur && cur->next)
	{
		if (cur->type == HEREDOC)
		{
			if (cur->next->type == WORD)
				(cur)->next->type = DELIMITER;
		}
		cur = cur->next;
	}
	return ;
}

void	onto_the_next_tok(t_token **cur)
{
	while ((*cur) && (*cur)->type != PIPE)
		(*cur) = (*cur)->next;
	if ((*cur) && (*cur)->type == PIPE)
		(*cur) = (*cur)->next;
}

t_proc	*main_parsing(t_token **token, t_data **data)
{
	t_proc	*proc_head;
	t_proc	*proc_curr;
	t_token	*cur;
	t_proc	*proc;

	proc_head = NULL;
	proc_curr = NULL;
	cur = (*token);
	while (cur)
	{
		proc = ft_newproc();
		if (!proc)
			break ;
		if (!proc_head)
			proc_head = proc;
		else
			proc_curr->next = proc;
		proc_curr = proc;
		fill_redirs(&cur, proc_curr);
		is_heredoc_token(token);
		fill_cmd(cur, proc_curr);
		onto_the_next_tok(&cur);
	}
	return (ft_procsize_index(&proc_head, data), proc_head);
}
