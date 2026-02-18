/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: althorel <althorel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/18 15:42:10 by althorel          #+#    #+#             */
/*   Updated: 2025/12/18 15:42:12 by althorel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*gc_substr(char const *s, unsigned int start, size_t len, t_label label)
{
	char		*dest;
	const char	*str;
	size_t		i;

	i = 0;
	str = &s[i + start];
	if (!s || ft_strlen(s) <= start)
		return (gc_strdup("", label));
	if (len > ft_strlen(str))
		len = ft_strlen(str);
	dest = gc_mem(MALLOC, len + 1, NULL, label);
	if (!dest)
		return (NULL);
	while (i < len && str[i])
	{
		dest[i] = str[i];
		i++;
	}
	dest[i] = '\0';
	return (dest);
}
