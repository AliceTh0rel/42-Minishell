/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   printf_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: althorel <althorel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 17:10:45 by althorel          #+#    #+#             */
/*   Updated: 2025/10/21 17:23:54 by althorel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_putnbr_lower(int fd, unsigned int n, int *len)
{
	char	*base;

	base = "0123456789abcdef";
	if (n >= 16)
		ft_putnbr_lower(fd, n / 16, len);
	ft_putchar_fd(fd, base[n % 16], len);
}

void	ft_putnbr_void(int fd, unsigned long ptr, int *len)
{
	if (ptr == 0)
	{	
		ft_putstr_fd(fd, "(nil)", len);
		return ;
	}
	else
	{
		ft_putstr_fd(fd, "0x", len);
		ft_putnbr_lowervoid(fd, ptr, len);
	}
}

void	ft_putnbr_long(int fd, long int n, int *len)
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
		ft_putnbr_long(fd, n / 10, len);
		ft_putnbr_long(fd, n % 10, len);
	}
}

void	ft_putnbr_unsigned(int fd, unsigned int n, int *len)
{
	if (n >= 0 && n <= 9)
		ft_putchar_fd(fd, n + '0', len);
	else
	{
		ft_putnbr_unsigned(fd, n / 10, len);
		ft_putnbr_unsigned(fd, n % 10, len);
	}
}

void	ft_putnbr_upper(int fd, unsigned int n, int *len)
{
	char	*base;

	base = "0123456789ABCDEF";
	if (n >= 16)
		ft_putnbr_upper(fd, n / 16, len);
	ft_putchar_fd(fd, base[n % 16], len);
}
