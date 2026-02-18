/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quote.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 11:12:09 by althorel          #+#    #+#             */
/*   Updated: 2025/12/18 21:24:46 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	which_quote(char c, int *sflag, int *dflag)
{
	if (*sflag == 0 && *dflag == 0)
	{
		if (c == '\'')
			*sflag = 1;
		else if (c == '\"')
			*dflag = 1;
	}
	else if (*sflag == 1 && c == '\'')
		*sflag = 0;
	else if (*dflag == 1 && c == '\"')
		*dflag = 0;
}

void	tab_quote(char **s)
{
	int	sflag;
	int	dflag;

	sflag = 0;
	dflag = 0;
	while (**s)
	{
		if (**s == '\'' || **s == '\"')
			which_quote(**s, &sflag, &dflag);
		if (ft_isspace(**s) && sflag == 0 && dflag == 0)
			break ;
		(*s)++;
	}
}

int	double_quote_check(char *s)
{
	int		flag;
	char	q;

	flag = 0;
	while (*s)
	{
		if (flag == 0 && is_quote(*s))
		{
			q = *s;
			flag = 1;
		}
		else if (flag == 1 && *s == q)
			flag = 0;
		s++;
	}
	if (flag == 1)
	{
		syntax_err("syntax error close quote\n", 2);
		return (1);
	}
	return (0);
}

int	quote_check(char **s)
{
	char	q;

	if (!s || !*s || !is_quote(**s))
		return (0);
	q = **s;
	(*s)++;
	while (**s && **s != q)
		(*s)++;
	if (**s == q)
	{
		(*s)++;
		return (1);
	}
	return (0);
}
