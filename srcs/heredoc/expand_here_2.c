/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_here_2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 00:02:44 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/19 00:04:30 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	handle_quote_char(char *line, t_expand *e)
{
	if (line[e->i] == '\'')
		e->sq = !e->sq;
	else
		e->dq = !e->dq;
	e->result[e->j++] = line[e->i++];
}

void	skip_var_name(char *line, int *i)
{
	(*i)++;
	while (line[*i] && (ft_isalnum(line[*i]) || line[*i] == '_'))
		(*i)++;
	if (line[*i] == '?')
		(*i)++;
}
