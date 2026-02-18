/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 22:40:43 by althorel          #+#    #+#             */
/*   Updated: 2025/12/18 21:20:47 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// static void	process_quote_remove(char *line, char *result, int *i, int *j)
// {
// 	int	sq;
// 	int	dq;

// 	sq = 0;
// 	dq = 0;
// 	while (line[*i])
// 	{
// 		if (line[*i] == '\'' && !dq)
// 		{
// 			sq = !sq;
// 			(*i)++;
// 			continue ;
// 		}
// 		if (line[*i] == '"' && !sq)
// 		{
// 			dq = !dq;
// 			(*i)++;
// 			continue ;
// 		}
// 		result[(*j)] = line[(*i)];
// 		(*j)++;
// 		(*i)++;
// 	}
// 	result[*j] = '\0';
// }

// char	*remove_export(char *line)
// {
// 	char	*result;
// 	int		i;
// 	int		j;

// 	if (!line || !*line)
// 		return (line);
// 	result = gc_mem(MALLOC, ft_strlen(line) + 1, NULL, GEN);
// 	if (!result)
// 		return (line);
// 	i = 0;
// 	j = 0;
// 	process_quote_remove(line, result, &i, &j);
// 	return (result);
// }

int	check_first_letter(char c)
{
	if (!(ft_isalpha(c)) && c != '_')
		return (0);
	return (1);
}

int	check_alnum(char *str)
{
	int	i;

	i = 0;
	while (str[i] && str[i] != '=')
	{
		if (!(ft_isalnum(str[i])) && str[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

void	search_and_replace(t_evpn **envp, char *args, int index)
{
	t_evpn	*current;
	int		j;

	current = *envp;
	j = 0;
	while (current && j < index)
	{
		current = current->next;
		j++;
	}
	if (current)
	{
		gc_mem(FREE, 0, current->var, ENV);
		current->var = gc_strdup(args, ENV);
	}
}
