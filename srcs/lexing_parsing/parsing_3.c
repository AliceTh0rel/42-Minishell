/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_3.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/18 21:41:31 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/18 21:41:39 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	parse_append_tok(t_token **it, int *i_out, t_proc **proc)
{
	if ((*proc)->outfile)
		(*proc)->outfile[*i_out++] = (*it)->next->value;
	(*it)->next->type = FILENAME;
	(*proc)->redout++;
}

void	parse_redout_tok(t_proc **proc, int *i_out, t_token **it)
{
	if ((*proc)->outfile)
		(*proc)->outfile[*i_out++] = (*it)->next->value;
	(*it)->next->type = FILENAME;
	(*proc)->redout++;
}

void	parse_redin_tok(t_proc **proc, int *i_in, t_token **it)
{
	if ((*proc)->infile)
		(*proc)->infile[*i_in++] = (*it)->next->value;
	(*it)->next->type = FILENAME;
	(*proc)->redin++;
}

void	alloc_for_in_redir(int nb_in, t_proc **proc)
{
	if (nb_in > 0)
	{
		(*proc)->infile = gc_mem(MALLOC, (nb_in + 1) * sizeof(char *), NULL,
				GEN);
		(*proc)->infile[nb_in] = NULL;
	}
}

void	alloc_for_out_redir(int nb_out, t_proc **proc)
{
	if (nb_out > 0)
	{
		(*proc)->outfile = gc_mem(MALLOC, (nb_out + 1) * sizeof(char *), NULL,
				GEN);
		(*proc)->outfile[nb_out] = NULL;
	}
}
