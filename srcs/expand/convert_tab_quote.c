/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   convert_tab_quote.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/18 15:13:37 by althorel          #+#    #+#             */
/*   Updated: 2025/12/19 00:21:00 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*get_env_value(const char *start, int len, t_evpn *env)
{
	int	env_len;

	if (!env || !start || len <= 0)
		return ("");
	while (env)
	{
		env_len = 0;
		while (env->var[env_len] && env->var[env_len] != '=')
			env_len++;
		if (env_len == len && ft_strncmp(env->var, start, len) == 0)
			return (&env->var[env_len + 1]);
		env = env->next;
	}
	return ("");
}

void	when_quote(char **s, int *sflag, int *dflag)
{
	if (**s == '\'' && !*dflag)
	{
		*sflag = !*sflag;
		(*s)++;
	}
	if (**s == '\"' && !*sflag)
	{
		*dflag = !*dflag;
		(*s)++;
	}
}

void	when_expand(char **s, t_evpn *env, char **new_line)
{
	char	*start;
	int		len;
	char	*value;

	start = *s + 1;
	len = 0;
	while (start[len] && !is_quote(start[len])
		&& start[len] != '$' && !ft_isspace(start[len]))
		len++;
	if (!check_expand(*s))
	{
		no_expand(s, new_line);
		return ;
	}
	if (*start == '?')
		question(s, new_line);
	else
	{
		value = get_env_value(start, len, env);
		while (*value)
			*(*new_line)++ = *value++;
		*s = start + len;
	}
}

void	new_string(char *s, char *new_line, t_evpn *env)
{
	int	sflag;
	int	dflag;

	sflag = 0;
	dflag = 0;
	while (*s)
	{
		if ((*s == '\'' && !dflag) || (*s == '\"' && !sflag))
		{
			when_quote(&s, &sflag, &dflag);
			continue ;
		}
		if (*s == '$' && !sflag)
		{
			when_expand(&s, env, &new_line);
			continue ;
		}
		*new_line++ = *s++;
	}
	*new_line = '\0';
}
