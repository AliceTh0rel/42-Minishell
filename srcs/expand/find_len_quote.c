/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_len_quote.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/18 13:06:08 by althorel          #+#    #+#             */
/*   Updated: 2025/12/19 13:09:20 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	len_expand(char *s, int len, t_evpn *env)
{
	int		env_len;
	char	*value;
	t_data	*data;

	data = get_data();
	s++;
	while (env)
	{
		env_len = 0;
		while ((env)->var[env_len] && (env)->var[env_len] != '=')
			env_len++;
		if (ft_strncmp((env)->var, s, len - 1) == 0 && env_len == len - 1)
		{
			value = (env)->var + env_len + 1;
			if ((env)->is_space_in_var == 1)
				data->expanded_var_has_space = 1;
			return (ft_strlen(value));
		}
		(env) = (env)->next;
	}
	return (0);
}

void	single_quote(char *sq, int *sflag, char *s, int *modif)
{
	*sq = *s;
	*sflag = 1;
	*modif = 1;
}

void	double_quote(char *dq, int *dflag, char *s, int *modif)
{
	*dq = *s;
	*dflag = 1;
	*modif = 1;
}

void	close_quote(int *len, int *sflag, int *dflag, int *modif)
{
	*len = *len - 2;
	*sflag = 0;
	*dflag = 0;
	*modif = 1;
}

void	with_expand(t_evpn *env, int *len, char **s, int *modif)
{
	char	*start;
	int		end;
	int		var_len;
	t_data	*data;

	data = get_data();
	start = *s;
	(*s)++;
	if (**s && **s == '?')
	{
		var_len = 1;
		end = ft_strlen(gc_itoa((data->exit_status), GEN));
		(*s)++;
	}
	else
	{
		var_len = 0;
		while ((*s)[var_len] && !is_quote((*s)[var_len]) && (*s)[var_len] != '$'
			&& !ft_isspace((*s)[var_len]))
			var_len++;
		end = len_expand(start, var_len + 1, env);
		*s += var_len;
	}
	*len = *len - (var_len + 1) + end;
	*modif = 1;
}
