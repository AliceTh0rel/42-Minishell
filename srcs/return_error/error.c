/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 15:31:15 by althorel          #+#    #+#             */
/*   Updated: 2025/12/18 21:25:22 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	other_error(char **tab)
{
	int	i;

	i = 0;
	while (tab[i] != NULL)
		i++;
	if (ft_strncmp(tab[0], "cd", 2) == 0 && i > 2)
	{
		syntax_err("minishell: cd: too many arguments\n", 1);
		return (1);
	}
	return (0);
}

int	main_syntax_err(char **tab)
{
	int	i;
	int	type;

	i = 0;
	while (tab[i])
	{
		type = find_type(&tab[i]);
		if (type == 1 && check_pipe(tab[i], next_or_empty(tab, i)))
			return (2);
		else if (type == 4 && check_redir_append(tab[i], next_or_empty(tab, i)))
			return (2);
		else if (type == 5 && check_heredoc(tab[i], next_or_empty(tab, i)))
			return (2);
		else if ((type == 2 || type == 3) && check_redir(next_or_empty(tab, i)))
			return (2);
		else if (double_quote_check(tab[i]))
			return (2);
		i++;
	}
	return (0);
}
