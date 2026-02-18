/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/18 23:20:34 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/18 23:25:43 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	heredoc_spotted_curr_proc(t_proc **proc, t_token **tok)
{
	int		proc_current;
	t_token	*save;

	proc_current = 0;
	save = (*tok);
	while ((*tok) && (*proc)->proc_index > proc_current)
	{
		if ((*tok)->type == PIPE)
			proc_current++;
		(*tok) = (*tok)->next;
	}
	while ((*tok) && (*tok)->type != PIPE)
	{
		if ((*tok)->type == HEREDOC)
			(*proc)->is_heredoc++;
		(*tok) = (*tok)->next;
	}
	(*tok) = save;
	if (((*proc)->is_heredoc))
		return (1);
	return (0);
}

void	heredoc_restore(t_proc *all_procs)
{
	t_data	*data;
	t_proc	*tmp;

	data = get_data();
	tmp = all_procs;
	while (tmp)
	{
		if (tmp->heredoc_fd[0] != -1)
			close(tmp->heredoc_fd[0]);
		if (tmp->heredoc_fd[1] != -1)
			close(tmp->heredoc_fd[1]);
		tmp = tmp->next;
	}
	if (data->fd_save_pipe[0] != -1)
		close(data->fd_save_pipe[0]);
	if (data->fd_save_pipe[1] != -1)
		close(data->fd_save_pipe[1]);
	return ;
}

char	*find_delim_ag(t_proc *proc, t_token *tok)
{
	int		current;
	char	*delimiter;
	int		times;
	t_data	*data;

	data = get_data();
	times = 0;
	delimiter = NULL;
	current = 0;
	while (tok && proc->proc_index > current)
	{
		if (tok->type == PIPE)
			current++;
		tok = tok->next;
	}
	while (tok && tok->type != PIPE && data->i >= times)
	{
		if (tok->type == DELIMITER)
		{
			delimiter = tok->value;
			times++;
		}
		tok = tok->next;
	}
	return (delimiter);
}

int	look_for_delim(char *line, t_token *tok, t_proc *proc)
{
	char	*delimiter;
	char	*clean_delim;
	int		delim_len;

	delimiter = find_delim_ag(proc, tok);
	if (check_if_expand(delimiter))
		clean_delim = modif_delim(delimiter);
	else
		clean_delim = delimiter;
	delim_len = ft_strlen(clean_delim);
	if (ft_strncmp(clean_delim, line, ft_strlen(clean_delim)) == 0
		&& line[delim_len] == '\0')
		return (1);
	return (0);
}

char	*rem_quo(char *s)
{
	char	*result;
	int		i;
	int		j;

	if (!s)
		return (NULL);
	result = gc_mem(MALLOC, ft_strlen(s) + 1, NULL, GEN);
	if (!result)
		return (NULL);
	i = 0;
	j = 0;
	while (s[i])
	{
		if (s[i] != '\'' && s[i] != '"')
			result[j++] = s[i];
		i++;
	}
	result[j] = '\0';
	return (result);
}
