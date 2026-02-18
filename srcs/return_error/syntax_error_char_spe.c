/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_error_char_spe.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/12 18:32:06 by althorel          #+#    #+#             */
/*   Updated: 2025/12/18 21:27:43 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	check_pipe(char *s1, char *s2)
{
	if (!s1)
		return (0);
	if (s1[1])
	{
		ft_printf(2, "minishell: syntax error near unexpected token `|'\n");
		return (2);
	}
	if (!*s2 || !s2)
	{
		ft_printf(2, "minishell: syntax error near unexpected token `|'\n");
		return (2);
	}
	return (0);
}

int	check_redir_append(char *s1, char *s2)
{
	char	*s;

	s = "minishell: syntax error near unexpected token `newline'";
	if (!s1)
		return (0);
	if (s1[2] == '>')
	{
		ft_printf(2, "minishell: syntax error near unexpected token `>>'\n");
		return (2);
	}
	if (!*s2 || !s2)
	{
		ft_printf(2, "%s\n", s);
		return (2);
	}
	if (*s2 == '|')
	{
		ft_printf(2, "minishell: syntax error near unexpected token `|'\n");
		return (2);
	}
	return (0);
}

int	check_heredoc(char *s1, char *s2)
{
	char	*s;

	s = "minishell: syntax error near unexpected token `newline'";
	if (!s1)
		return (0);
	if (s1[2] == '<')
	{
		ft_printf(2, "minishell: syntax error near unexpected token `<<'\n");
		return (2);
	}
	if (!*s2 || !s2)
	{
		ft_printf(2, "%s\n", s);
		return (2);
	}
	if (*s2 == '|')
	{
		ft_printf(2, "minishell: syntax error near unexpected token `|'\n");
		return (2);
	}
	return (0);
}

int	check_redir(char *s2)
{
	char	*s;

	s = "minishell: syntax error near unexpected token `newline'";
	if (!*s2 || !s2)
	{
		ft_printf(2, "%s\n", s);
		return (2);
	}
	if (*s2 == '|')
	{
		ft_printf(2, "minishell: syntax error near unexpected token `|'\n");
		return (2);
	}
	return (0);
}

char	*next_or_empty(char **tab, int i)
{
	if (!tab)
		return ("");
	if (tab[i + 1])
		return (tab[i + 1]);
	return ("");
}
