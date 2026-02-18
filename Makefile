# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/10/15 18:08:35 by althorel          #+#    #+#              #
#    Updated: 2025/12/19 15:12:33 by ptricaud         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME			=	minishell

# NAME_BONUS		=	pipex_bonus

CFLAGS			=	-Wall -Wextra -Werror -I ${INCLD_DIR} -g3 

CREADLINE_FLAGS =	-lreadline

CC				=	cc

COLOUR_GREEN	=	\033[0;32m

COLOUR_END		=	\033[0m

# **************************************************************************** #
#                                                                              #
#                                  LIBFT                                       #
#                                                                              #
# **************************************************************************** #


LIB				=	libft.a

LIBFT_FOLDER 	=	libft/

LIB_DIR			=	${LIBFT_FOLDER}lib/

LIB_SOURCES		=	${LIBFT_FOLDER}*/*.c

LIB_INCLD_DIR	=	${LIBFT_FOLDER}includes/

LIB_INCLD		= 	${LIB_INCLD_DIR}libft.h

LIB_PATH		=	$(addprefix ${LIB_DIR}, ${LIB})

# **************************************************************************** #
#                                                                              #
#                                  SOURCES                                     #
#                                                                              #
# **************************************************************************** #

SOURCES_PATH	=	srcs/

SOURCES_MAIN	= 	main/main.c \
					main/main_utils_1.c \
					main/main_utils_2.c \
					main/main_utils_3.c \
					main/main_utils_4.c \
					
SOURCES_LEXER	=	lexing_parsing/token_tab.c \
					lexing_parsing/token_lst.c \
					lexing_parsing/main_lexing.c \
					lexing_parsing/quote.c \
					lexing_parsing/spe_char.c \
					lexing_parsing/parsing.c \
					lexing_parsing/parsing_2.c \
					lexing_parsing/parsing_3.c \

SOURCES_EXPAND	=	expand/main_expand_1.c \
					expand/main_expand_2.c \
					expand/find_len_quote.c \
					expand/convert_tab_quote.c \
					expand/convert_suite.c \

SOURCES_BUILTIN	=	builtin/pwd.c \
					builtin/export.c \
					builtin/export_2.c \
					builtin/env.c \
					builtin/unset.c \
					builtin/cd.c \
					builtin/echo.c \
					builtin/exit.c \

SOURCES_ERROR	=	return_error/err_msg.c \
					return_error/exit_prompt.c \
					return_error/syntax_error_char_spe.c \
					return_error/error.c \

SOURCES_GARBAGE   = garbage_collector/gc_utils.c \
					garbage_collector/gc_strdup.c \
					garbage_collector/gc_substr.c \
					garbage_collector/gc_strjoin.c \
					garbage_collector/gc_split.c \
					garbage_collector/gc_itoa.c \
					garbage_collector/env_lst.c \
					garbage_collector/env_utils.c \
					garbage_collector/err_msg.c \
					garbage_collector/extra_data.c \

SOURCES_EXEC    =   exec/lst_to_array.c \
					exec/exec_1.c \
					exec/exec_2.c \
					exec/exec_3.c \
					exec/exec_4.c \
					exec/exec_5.c \
					exec/exec_6.c \
					exec/exec_7.c \
					exec/exec_8.c \
					exec/exec_9.c \
					exec/exec_10.c \

SOURCES_MISC	=	misc/ft_isspace_null.c \
					misc/protectors.c \

SOURCES_SIG    =	sig/ctrl.c \
					sig/ctrl_c.c \

SOURCES_HEREDOC =	heredoc/heredoc_1.c \
					heredoc/heredoc_2.c \
					heredoc/expand_here_1.c \
					heredoc/expand_here_2.c \
					heredoc/delim.c \
					

# **************************************************************************** #
#                                                                              #
#                                  OBJECTS                                     #
#                                                                              #
# **************************************************************************** #

OBJECTS_PATH	=	objs/

OBJECTS			=	$(addprefix ${OBJECTS_PATH}, ${SOURCES_MAIN:.c=.o}) \
					$(addprefix ${OBJECTS_PATH}, ${SOURCES_LEXER:.c=.o}) \
					$(addprefix ${OBJECTS_PATH}, ${SOURCES_PARSING:.c=.o}) \
					$(addprefix ${OBJECTS_PATH}, ${SOURCES_BUILTIN:.c=.o}) \
					$(addprefix ${OBJECTS_PATH}, ${SOURCES_ERROR:.c=.o}) \
					$(addprefix ${OBJECTS_PATH}, ${SOURCES_GARBAGE:.c=.o}) \
					$(addprefix ${OBJECTS_PATH}, ${SOURCES_EXEC:.c=.o}) \
					$(addprefix ${OBJECTS_PATH}, ${SOURCES_EXPAND:.c=.o}) \
					$(addprefix ${OBJECTS_PATH}, ${SOURCES_MISC:.c=.o}) \
					$(addprefix ${OBJECTS_PATH}, ${SOURCES_SIG:.c=.o}) \
					$(addprefix ${OBJECTS_PATH}, ${SOURCES_HEREDOC:.c=.o}) \

# **************************************************************************** #
#                                                                              #
#                                  INCLUDES                                    #
#                                                                              #
# **************************************************************************** #

INCLD_DIR		=	./includes/

INCLD			=	${INCLD_DIR}minishell.h

# **************************************************************************** #
#                                                                              #
#                                  RULES                                       #
#                                                                              #
# **************************************************************************** #

all: $(NAME)
		@echo ",---.    ,---.\033[31m.-./\`)\033[0m ,---.   .--.\033[31m.-./\`)\033[0m    .-'''-. .---.  .---.     .-''-.    .---.     .---.      "
		@echo "|    \  /    |\033[31m\ .-.')\033[0m|    \  |  |\033[31m\ .-.')\033[0m  / \033[38;5;81m_\033[0m     \|   |  |\033[1;33m_ _\033[0m|   .'\033[38;5;205m_ _\033[0m   \   | \033[1;35m,_\033[0m|     | \033[1;35m,_\033[0m|      "
		@echo "|  ,  \/  ,  |\033[31m/ \`-' \\\\\033[0m|  ,  \\ |  |\033[31m/ \`-' \\\\\033[0m \033[38;5;81m(\`' )\033[0m/\`--'|   |  \033[1;33m( ' )\033[0m  / \033[38;5;205m( \` )\033[0m   \'\033[1;35m,-./  )   ,-./  )\033[0m      "
		@echo "|  |\\\\\033[38;5;141m_\033[0m   /|  | \033[31m\`-'\`\"\`\033[0m|  |\\\\\033[32m_\033[0m \\|  | \033[31m\`-'\`\"\`\033[0m\033[38;5;81m(_ o _)\033[0m.   |   '-\033[1;33m(_{;}_)\033[0m. \033[38;5;205m(_ o _)\033[0m  |\033[1;35m\\  '_ '\`) \\  '_ '\`)\033[0m    "
		@echo "|  \033[38;5;141m_( )_\033[0m/ |  | .---. |  \033[32m_( )_\033[0m\  | .---.  \033[38;5;81m(_,_)\033[0m. '. |      \033[1;33m(_,_)\033[0m |  \033[38;5;205m(_,_)\033[0m___| \033[1;35m> (_)  )  > (_)  )\033[0m    "
		@echo "| \033[38;5;141m(_ o _)\033[0m |  | |   | | \033[32m(_ o _)\033[0m  | |   | .---.  \  :| \033[1;33m_ _\033[0m--.   | '  \   .---.\033[1;35m(  .  .-' (  .  .-'\033[0m    "
		@echo "|  \033[38;5;141m(_,_)\033[0m  |  | |   | |  \033[32m(_,_)\033[0m\  | |   | \    \`-'  ||\033[1;33m( ' )\033[0m |   |  \  \`-'    / \033[1;35m\`-'\`-'\033[0m|___\033[1;35m\`-'\`-'\033[0m|___  "
		@echo "|  |      |  | |   | |  |    |  | |   |  \       / \033[1;33m(_{;}_)\033[0m|   |   \       /   |        \|        \ "
		@echo "'--'      '--' '---' '--'    '--' '---'   \`-...-'  '\033[1;33m(_,_)\033[0m '---'    \`'-..-'    \`--------\`\`--------\` "
		@echo "																									"                                                                                                  


# bonus: ${NAME_BONUS}

${LIB_PATH}: ${LIB_SOURCES} ${LIB_INCLD}
# 	@echo "Compilation - Libft\n"
	@make -C ${LIBFT_FOLDER} --no-print-directory
	@echo "${COLOUR_GREEN}\33[2K\nLibft compiled\n${COLOUR_END}"

${NAME}: ${OBJECTS} ${LIB_PATH} ${INCLD}
# 	@echo "Compilation - Minishell\n"
	@${CC} ${CFLAGS} ${CREADLINE_FLAGS} ${OBJECTS} ${LIB_PATH} -o ${NAME}
	@echo "${COLOUR_GREEN}Minishell compiled\n${COLOUR_END}"

# ${NAME_BONUS}: ${OBJECTS_BONUS} ${LIB_PATH} ${INCLD}
# 	@echo "Compilation - Pipex Bonus\n"
# 	@${CC} ${CFLAGS} ${OBJECTS_BONUS} ${LIB_PATH} -o ${NAME_BONUS}
# 	@echo "${COLOUR_GREEN}Pipex Bonus compiled\n${COLOUR_END}"

${OBJECTS_PATH}%.o:	${SOURCES_PATH}%.c $(INCLD)
	@mkdir -p ${dir $@}
	@${CC} ${CFLAGS} -c $< -o $@

clean:
	@make fclean -C libft/ --no-print-directory
	@rm -rf ${OBJECTS_PATH}

fclean:
	@make fclean -C libft/ --no-print-directory
	@rm -rf ${OBJECTS_PATH}
	@rm -f ${NAME}  
	@echo "${COLOUR_GREEN}Minishell cleaned${COLOUR_END}"

re: fclean all

.PHONY: fclean clean all re