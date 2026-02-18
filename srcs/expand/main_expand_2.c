/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_expand_2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 00:17:28 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/19 00:22:40 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	check_expand(char *s)
{
	if (s[1] == '\0')
		return (0);
	if (ft_isalpha(s[1]) || s[1] == '_')
		return (1);
	if (s[1] == '?')
		return (1);
	return (0);
}

void	find_new_len(char *s, int *len, t_evpn *env, int *modif)
{
	int		sflag;
	int		dflag;
	char	sq;
	char	dq;

	sflag = 0;
	dflag = 0;
	sq = '\'';
	dq = '\"';
	while (*s)
	{
		if (*s == '\'' && sflag == 0 && dflag == 0)
			single_quote(&sq, &sflag, s, modif);
		else if (*s == '\"' && dflag == 0 && sflag == 0)
			double_quote(&dq, &dflag, s, modif);
		else if (*s == '$' && sflag == 0 && check_expand(s))
		{
			with_expand(env, len, &s, modif);
			continue ;
		}
		else if ((*s == dq && dflag == 1) || (*s == sq && sflag == 1))
			close_quote(len, &sflag, &dflag, modif);
		s++;
	}
}

void	clean_tab_token(char **s, int new_len, t_evpn *env)
{
	char	*new_line;

	new_line = gc_mem(MALLOC, sizeof(char) * (new_len + 1), NULL, GEN);
	if (!new_line)
		return ;
	new_string(*s, new_line, env);
	*s = new_line;
}

int	token_has_unquoted_spaces(char *str)
{
	int	i;
	int	in_double;
	int	in_single;

	i = 0;
	in_double = 0;
	in_single = 0;
	while (str[i])
	{
		if (str[i] == '"' && !in_single)
			in_double = !in_double;
		else if (str[i] == '\'' && !in_double)
			in_single = !in_single;
		else if (ft_isspace(str[i]) && !in_double && !in_single)
			return (1);
		i++;
	}
	return (0);
}

t_token	*create_word_token(char *word, t_token *after)
{
	t_token	*new_token;

	new_token = gc_mem(MALLOC, sizeof(t_token), NULL, GEN);
	new_token->value = gc_strdup(word, GEN);
	new_token->type = WORD;
	new_token->next = after;
	return (new_token);
}
