/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: althorel <althorel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/18 15:42:22 by althorel          #+#    #+#             */
/*   Updated: 2025/12/18 15:56:41 by althorel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	*gc_malloc(t_data *data, size_t size, void *ptr, t_label label)
{
	t_garbage	*new;

	new = ft_calloc(1, sizeof(t_garbage));
	if (!new)
		return (perror("malloc"), cleanup_all(),
			exit(EXIT_FAILURE), NULL);
	if (ptr)
		new->ptr = ptr;
	else
		new->ptr = ft_calloc(1, size);
	if (!new->ptr)
		return (perror("malloc"), cleanup_all(),
			exit(EXIT_FAILURE), NULL);
	new->label = label;
	if (data->garbage)
	{
		new->next = data->garbage;
		data->garbage = new;
	}
	else if (data->garbage == NULL)
	{
		new->next = NULL;
		data->garbage = new;
	}
	return (new->ptr);
}

void	*gc_free(t_data *data, void *ptr, t_label label)
{
	t_garbage	*cur;
	t_garbage	*prev;

	cur = data->garbage;
	prev = NULL;
	while (cur)
	{
		if (cur->ptr == ptr && cur->label == label)
		{
			if (cur->ptr)
				free(cur->ptr);
			if (prev)
				prev->next = cur->next;
			else
				data->garbage = cur->next;
			free(cur);
			return (NULL);
		}
		prev = cur;
		cur = cur->next;
	}
	return (NULL);
}

static void	remove_gc_node(t_data *data, t_garbage *cur, t_garbage *prev)
{
	if (cur->ptr)
		free(cur->ptr);
	if (prev)
		prev->next = cur->next;
	else
		data->garbage = cur->next;
	free(cur);
}

static void	*gc_full_clean(t_data *data, t_label label)
{
	t_garbage	*cur;
	t_garbage	*tmp;
	t_garbage	*prev;

	cur = data->garbage;
	prev = NULL;
	while (cur)
	{
		tmp = cur->next;
		if (cur->label == label)
		{
			remove_gc_node(data, cur, prev);
			cur = tmp;
		}
		else
		{
			prev = cur;
			cur = cur->next;
		}
	}
	return (NULL);
}

void	*gc_mem(t_mem type, size_t size, void *ptr, t_label label)
{
	t_data		*data;
	t_garbage	*garb;

	data = get_data();
	garb = data->garbage;
	if (type == MALLOC)
		return (gc_malloc(data, size, ptr, label));
	else if (type == FULL_CLEAN && garb)
		return (gc_full_clean(data, label));
	else if (type == FREE && garb)
		return (gc_free(data, ptr, label));
	return (NULL);
}
