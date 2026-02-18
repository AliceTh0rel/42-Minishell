/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   delim.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: althorel <althorel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/14 17:32:43 by althorel          #+#    #+#             */
/*   Updated: 2025/12/14 17:33:59 by althorel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*modif_delim(char *s)
{
	char	*result;
	int		i;
	int		j;
	int		len;

	len = ft_strlen(s);
	result = gc_mem(MALLOC, len + 1, NULL, GEN);
	if (!result)
		return (NULL);
	i = 0;
	j = 0;
	while (s[i])
	{
		if (s[i] == '\'' || s[i] == '"')
		{
			i++;
			continue ;
		}
		result[j] = s[i];
		i++;
		j++;
	}
	result[j] = '\0';
	return (result);
}

int	check_if_expand(char *s)
{
	if (*s == '\'' || *s == '"')
	{	
		return (1);
	}
	else
		return (0);
}
