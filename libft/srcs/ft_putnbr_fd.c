/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: althorel <althorel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 13:51:05 by althorel          #+#    #+#             */
/*   Updated: 2025/10/21 17:20:07 by althorel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_putnbr_fd(int fd, int n, int *len)
{
	if (n == -2147483648)
	{
		ft_putstr_fd(fd, "-2147483648", len);
		return ;
	}
	if (n < 0)
	{
		ft_putchar_fd(fd, '-', len);
		n *= -1;
	}
	if (n >= 0 && n <= 9)
		ft_putchar_fd(fd, n + '0', len);
	else
	{
		ft_putnbr_fd(fd, n / 10, len);
		ft_putnbr_fd(fd, n % 10, len);
	}
}
