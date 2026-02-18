/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: althorel <althorel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/02 12:55:24 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/18 15:39:41 by althorel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	count_word(char const *s, char c)
{
	int	nb;

	nb = 0;
	while (*s)
	{
		if (*s != c)
		{
			nb++;
			while (*s && *s != c)
			s++;
		}
		else
			s++;
	}
	return (nb);
}

void	gc_free_split(char **tab, t_label label)
{
	int	i;

	i = 0;
	while (tab[i])
		gc_mem(FREE, 0, (tab[i++]), label);
	free(tab);
}

char	**gc_split(char const *s, char c, t_label label)
{
	char		**tab;
	char const	*start;
	int			len;
	int			nb;
	int			j;

	nb = count_word(s, c);
	tab = gc_mem(MALLOC, sizeof(char *) * (nb + 1), NULL, label);
	if (!tab)
		return (NULL);
	j = 0;
	while (*s && j < nb)
	{
		while (*s == c)
			s++;
		start = s;
		while (*s && *s != c)
			s++;
		len = s - start;
		tab[j] = gc_substr(start, 0, len, label);
		if (!tab[j])
			return (gc_free_split(tab, label), NULL);
		j++;
	}
	return (tab[j] = NULL, tab);
}
