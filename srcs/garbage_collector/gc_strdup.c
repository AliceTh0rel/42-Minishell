/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: althorel <althorel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/18 15:39:53 by althorel          #+#    #+#             */
/*   Updated: 2025/12/18 15:40:01 by althorel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*gc_strdup(const char *s, t_label label)
{
	char	*str;
	size_t	len;

	len = ft_strlen(s);
	str = gc_mem(MALLOC, sizeof(*str) * (len + 1), NULL, label);
	if (!str)
		return (NULL);
	if (str)
	{
		ft_strlcpy(str, s, len + 1);
		return (str);
	}
	else
		return (0);
}
