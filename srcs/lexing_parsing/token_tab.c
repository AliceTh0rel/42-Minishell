/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_tab.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 12:18:28 by althorel          #+#    #+#             */
/*   Updated: 2025/12/18 21:25:10 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	count_word(char *s)
{
	int	nb;

	nb = 0;
	while (*s)
	{
		while (ft_isspace(*s))
			s++;
		if (*s)
		{
			nb++;
			if (is_quote(*s))
				tab_quote(&s);
			else
				while_spe_char(&s);
		}
	}
	return (nb);
}

void	next_rank(char **s, char **start, int *len)
{
	*start = *s;
	if (is_quote(**s))
		tab_quote(s);
	else
		while_spe_char(s);
	*len = *s - *start;
}

char	**ft_split_shell(char *s)
{
	char		**tab;
	char		*start;
	int			len;
	int			nb;
	int			j;

	if (!s)
		return (NULL);
	nb = count_word(s);
	tab = gc_mem(MALLOC, sizeof(char *) * (nb + 1), NULL, GEN);
	if (!tab)
		return (NULL);
	j = 0;
	while (*s && j < nb)
	{
		while (ft_isspace(*s))
			s++;
		next_rank(&s, &start, &len);
		tab[j] = gc_substr(start, 0, len, GEN);
		if (!tab[j])
			return (gc_mem(FULL_CLEAN, 0, NULL, GEN));
		j++;
	}
	return (tab[j] = NULL, tab);
}
