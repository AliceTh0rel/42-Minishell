/* ************************************************************************** */
/*				                                                             */
/*                                                        :::      ::::::::   */
/*   expand_here.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: althorel <althorel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/13 19:17:48 by althorel          #+#    #+#             */
/*   Updated: 2025/12/14 16:28:30 by althorel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_env_value(char *var_name, t_evpn *env)
{
	while (env)
	{
		if (ft_strncmp(env->var, var_name, ft_strlen(var_name)) == 0
			&& env->var[ft_strlen(var_name)] == '=')
		{
			return (env->var + ft_strlen(var_name) + 1);
		}
		env = env->next;
	}
	return (NULL);
}

char	*get_var_value(char *var_start, t_evpn *env)
{
	char	var_name[256];
	int		i;
	t_data	*data;

	if (*var_start != '$')
		return (NULL);
	var_start++;
	i = 0;
	if (*var_start == '?')
	{
		data = get_data();
		return (gc_itoa((data->exit_status), GEN));
	}
	while (*var_start && (ft_isalnum(*var_start) || *var_start == '_'))
		var_name[i++] = *var_start++;
	var_name[i] = '\0';
	return (get_env_value(var_name, env));
}

void	handle_dollar(char *line, t_expand *e, t_evpn *env)
{
	char	*var_value;

	var_value = get_var_value(&line[e->i], env);
	if (var_value)
	{
		while (*var_value)
			e->result[e->j++] = *var_value++;
		skip_var_name(line, &e->i);
	}
	else
		e->result[e->j++] = line[e->i++];
}

char	*expand_heredoc_line(char *line, t_evpn *env, int dq, int sq)
{
	t_expand	exp;

	if (!line || !*line)
		return (line);
	exp.result = gc_mem(MALLOC, 4096, NULL, GEN);
	if (!exp.result)
		return (line);
	exp.i = 0;
	exp.j = 0;
	exp.dq = dq;
	exp.sq = sq;
	while (line[exp.i])
	{
		if ((line[exp.i] == '\'' && !exp.dq) || (line[exp.i] == '"' && !exp.sq))
			handle_quote_char(line, &exp);
		else if (line[exp.i] == '$')
			handle_dollar(line, &exp, env);
		else
			exp.result[exp.j++] = line[exp.i++];
	}
	exp.result[exp.j] = '\0';
	return (exp.result);
}
