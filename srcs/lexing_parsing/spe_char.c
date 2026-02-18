/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   spe_char.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: althorel <althorel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 15:46:00 by althorel          #+#    #+#             */
/*   Updated: 2025/11/25 11:54:24 by althorel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_specchar(char c)
{
	if (c == '|' || c == '<' || c == '>')
		return (1);
	return (0);
}

int	while_spe_char(char **s)
{
	char	c;

	if (is_specchar(**s))
	{
		c = **s;
		while (**s && **s == c)
			(*s)++;
		return (1);
	}
	else
	{
		while (**s && !ft_isspace(**s) && !is_specchar(**s))
		{
			if (is_quote(**s))
				quote_check(s);
			else
				(*s)++;
		}
		return (1);
	}
	return (0);
}

void	spe_char(char **s)
{
	if (**s == '|')
	{
		while (**s && **s == '|')
			(*s)++;
	}
	else if (**s == '<')
	{
		while (**s && **s == '<')
			(*s)++;
	}
	else if (**s == '>')
	{
		while (**s && **s == '>')
			(*s)++;
	}
	else
	{
		while (**s && !ft_isspace(**s))
		{
			if (is_quote(**s))
				quote_check(s);
			else
				(*s)++;
		}
	}
}
