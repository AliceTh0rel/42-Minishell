/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/20 16:58:05 by althorel          #+#    #+#             */
/*   Updated: 2025/12/19 15:06:22 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H

# define MINISHELL_H

// personnel biblio
# include "../libft/includes/libft.h"
# include "btin.h"
# include "garbage.h"
# include "parsing.h"
# include "exec.h"
# include "heredoc.h"
# include "main_utils.h"

//read
# include <readline/history.h>
# include <readline/readline.h>

//autres
# include <sys/types.h>
# include <sys/wait.h>
# include <errno.h>
# include <limits.h>
# include <stdlib.h>
# include <signal.h>
# include <stdio.h>
# include <strings.h>
# include <unistd.h>
# include <fcntl.h> 

// color
# define RED "\x1B[31m"
# define GREEN "\x1B[32m"
# define YELLOW "\x1B[33m"
# define BLUE "\x1B[34m"
# define MAGENTA "\x1B[35m"
# define CYAN "\x1B[36m"
# define WHITE "\x1B[37m"
# define RESET "\x1B[0m"

#endif
