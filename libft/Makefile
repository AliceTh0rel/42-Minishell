# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: althorel <althorel@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/04/30 17:27:20 by althorel          #+#    #+#              #
#    Updated: 2025/11/12 16:12:55 by althorel         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME			=	libft.a

LIB_PATH		=	lib/

CFLAGS			=	-Wall -Wextra -Werror -I ${INCLD_DIR} -g3

CC				=	cc

RM 				=	rm -rf


# **************************************************************************** #
#                                                                              #
#                                  COLORS                                      #
#                                                                              #
# **************************************************************************** #

COLOUR_GREEN	=	\033[0;32m

YELLOW			=	\033[0;33m

COLOUR_END		=	\033[0m

# **************************************************************************** #
#                                                                              #
#                                  SOURCES                                     #
#                                                                              #
# **************************************************************************** #

SOURCES_PATH	=	./srcs/

SOURCES_MAIN	= 	ft_atoi.c\
					ft_bzero.c\
					ft_calloc.c\
					ft_isalnum.c\
					ft_isspace.c\
					ft_isalpha.c\
					ft_isascii.c\
					ft_isdigit.c\
					ft_isprint.c\
					ft_isquote.c\
					ft_memchr.c\
					ft_memcmp.c\
					ft_memcpy.c\
					ft_memmove.c\
					ft_memset.c\
					ft_strchr.c\
					ft_strdup.c\
					ft_strlcat.c\
					ft_strlcpy.c\
					ft_strlen.c\
					ft_strnstr.c\
					ft_strrchr.c\
					ft_strncmp.c\
					ft_tolower.c\
					ft_toupper.c\
					ft_putchar_fd.c\
					ft_putendl_fd.c\
					ft_putnbr_fd.c\
					ft_putstr_fd.c\
					ft_striteri.c\
					ft_strmapi.c\
					ft_substr.c\
					ft_strjoin.c\
					ft_strtrim.c\
					ft_itoa.c\
					ft_split.c\
					ft_lstnew_bonus.c\
					ft_lstadd_front_bonus.c\
					ft_lstsize_bonus.c\
					ft_lstlast_bonus.c\
					ft_lstadd_back_bonus.c\
					ft_lstdelone_bonus.c\
					ft_lstclear_bonus.c\
					ft_lstiter_bonus.c\
					ft_lstmap_bonus.c\
					ft_printf.c \
					ft_printf_utils.c \

# **************************************************************************** #
#                                                                              #
#                                  OBJECTS                                     #
#                                                                              #
# **************************************************************************** #

OBJECTS_PATH	=	objs/

OBJECTS			=	$(addprefix ${OBJECTS_PATH}, ${SOURCES_MAIN:.c=.o}) \

# **************************************************************************** #
#                                                                              #
#                                  INCLUDES                                    #
#                                                                              #
# **************************************************************************** #

INCLD_DIR		=	./includes/

INCLD			=	${INCLD_DIR}libft.h

# **************************************************************************** #
#                                                                              #
#                                  RULES                                       #
#                                                                              #
# **************************************************************************** #

all: ${NAME}

${NAME} : ${OBJECTS} ${INCLD}
	@mkdir -p lib
	@ar -rcs ${NAME} ${OBJECTS}
	@mv ${NAME} ${LIB_PATH}

${OBJECTS_PATH}%.o:	${SOURCES_PATH}%.c
	@mkdir -p ${dir $@}
	@${CC} ${CFLAGS} -c $< -o $@ && printf "\33[2K\r${YELLOW}Compiling Libft :${COLOUR_END} $@" 

clean: 
	@rm -rf ${OBJECTS_PATH}

fclean: 
	@rm -rf ${LIB_PATH} ${OBJECTS_PATH}
	@echo "${COLOUR_GREEN}libft cleaned\n${COLOUR_END}"

re: fclean all

.PHONY: fclean clean all re
