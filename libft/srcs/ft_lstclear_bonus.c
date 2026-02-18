/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstclear_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptricaud <ptricaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 16:05:43 by althorel          #+#    #+#             */
/*   Updated: 2025/11/05 17:06:07 by ptricaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstclear(t_list **lst)
{
	if (!lst || !(*lst))
		return ;
	if ((*lst)->next)
		ft_lstclear((&(*lst)->next));
	free(*lst);
	*lst = NULL;
}
/*
void	del(void *ptr)
{
	free(ptr);
}
	
int main(void)
{
	t_list 	*lst = NULL;
	t_list	*node1 = ft_lstnew("OK1");
	t_list	*node2 = ft_lstnew("OK2");
	t_list	*node3 = ft_lstnew("OK3");
	ft_lstadd_front(&lst, node1);
	ft_lstadd_front(&lst, node2);
	ft_lstadd_front(&lst, node3);
	printf("%d", ft_lstsize(lst));
	ft_lstclear(&lst, &del);
	if (!lst)
	printf("ok");
	else
	printf("pas ok");
	return (0);
}
*/
