/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_utils_1.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 15:04:07 by ptricaud          #+#    #+#             */
/*   Updated: 2025/12/19 15:13:07 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_rainbow_prompt(void)
{
	static char	prompt[256];

	ft_strlcpy(prompt, "💕 Alice & Pierre 💕 ➜ ", 256);
	return (prompt);
}

char	*get_token_name(t_token_type type)
{
	if (type == PIPE)
		return ("PIPE");
	else if (type == REDIRECT_IN)
		return ("REDIRECT_IN");
	else if (type == REDIRECT_OUT)
		return ("REDIRECT_OUT");
	else if (type == REDIRECT_APPEND)
		return ("REDIRECT_APPEND");
	else if (type == FILENAME)
		return ("FILENAME");
	else if (type == HEREDOC)
		return ("HEREDOC");
	else
		return ("WORD");
}

int	is_a_btin(char **cmd_tab)
{
	if (!cmd_tab)
		return (0);
	if (ft_strncmp(cmd_tab[0], "export", 7) == 0)
		return (1);
	if (ft_strncmp(cmd_tab[0], "env", 4) == 0)
		return (1);
	if (ft_strncmp(cmd_tab[0], "unset", 6) == 0)
		return (1);
	if (ft_strncmp(cmd_tab[0], "echo", 5) == 0)
		return (1);
	if (ft_strncmp(cmd_tab[0], "pwd", 4) == 0)
		return (1);
	if (ft_strncmp(cmd_tab[0], "cd", 3) == 0)
		return (1);
	if (ft_strncmp(cmd_tab[0], "exit", 5) == 0)
		return (1);
	return (0);
}

void	is_hd_still_open(t_proc *proc)
{
	t_proc	*current;

	current = proc;
	while (current)
	{
		if (current->heredoc_fd[0] != -1)
		{
			close(current->heredoc_fd[0]);
			current->heredoc_fd[0] = -1;
		}
		if (current->heredoc_fd[1] != -1)
		{
			close(current->heredoc_fd[1]);
			current->heredoc_fd[1] = -1;
		}
		current = current->next;
	}
}

t_evpn	*update_underscore_env(t_evpn **env, t_proc *proc)
{
	t_evpn	*u_index;
	int		last_arg_idx;
	char	*new_underscore;

	u_index = *env;
	while (u_index && ft_strncmp(u_index->var, "_=", 2) != 0)
		u_index = u_index->next;
	if (proc && proc->cmd_tab && proc->cmd_tab[0] && u_index)
	{
		last_arg_idx = 0;
		while (proc->cmd_tab[last_arg_idx])
			last_arg_idx++;
		last_arg_idx--;
		new_underscore = gc_strdup("_=", ENV);
		new_underscore = gc_strjoin(new_underscore, proc->cmd_tab[last_arg_idx],
				ENV);
		u_index->var = new_underscore;
	}
	return (*env);
}
