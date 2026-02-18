/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_expand_1.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 11:53:39 by althorel          #+#    #+#             */
/*   Updated: 2025/12/19 00:22:18 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_and_replace(t_token **token, char **words, int i)
{
	gc_mem(FREE, 0, (*token)->value, GEN);
	(*token)->value = gc_strdup(words[i], GEN);
}

t_token	*split_expanded_token(t_token *token, char *expanded)
{
	char	**words;
	int		i;
	t_token	*last;

	if (!token_has_unquoted_spaces(expanded))
		return (token);
	words = gc_split(expanded, ' ', GEN);
	if (!words || !words[0])
		return (token);
	last = token;
	i = 0;
	while (words[i])
	{
		if (i == 0)
			free_and_replace(&token, words, i);
		else
		{
			last->next = create_word_token(words[i], last->next);
			last = last->next;
		}
		i++;
	}
	gc_mem(FREE, 0, words, GEN);
	return (last);
}

int	skip_heredoc_token(t_token **token, int *flag_heredoc)
{
	if ((*token)->type == HEREDOC)
	{
		*flag_heredoc = 1;
		*token = (*token)->next;
		return (1);
	}
	if (*flag_heredoc == 1)
	{
		*flag_heredoc = 0;
		*token = (*token)->next;
		return (1);
	}
	return (0);
}

void	expand_token(t_token **token, t_evpn *env)
{
	int		new_len;
	int		modif;
	t_data	*data;

	modif = 0;
	data = get_data();
	data->expanded_var_has_space = 0;
	new_len = ft_strlen((*token)->value);
	find_new_len((*token)->value, &new_len, env, &modif);
	if (modif == 1)
	{
		clean_tab_token(&(*token)->value, new_len, env);
		if (data->expanded_var_has_space == 1)
			*token = split_expanded_token(*token, (*token)->value);
	}
}

void	main_expand(t_token *token, t_evpn *env)
{
	int	flag_heredoc;

	flag_heredoc = 0;
	while (token)
	{
		if (skip_heredoc_token(&token, &flag_heredoc))
			continue ;
		expand_token(&token, env);
		token = token->next;
	}
}
