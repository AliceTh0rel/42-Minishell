/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: althorel <althorel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 17:10:49 by althorel          #+#    #+#             */
/*   Updated: 2025/10/21 17:26:42 by althorel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_putnbr_lowervoid(int fd, unsigned long n, int *len)
{
	char	*base;

	base = "0123456789abcdef";
	if (n >= 16)
		ft_putnbr_lowervoid(fd, n / 16, len);
	ft_putchar_fd(fd, base[n % 16], len);
}

int	ft_check_letter(int fd, char c, va_list *ap, int *len)
{
	if (c == '%')
		ft_putchar_fd(fd, '%', len);
	else if (c == 'c')
		ft_putchar_fd(fd, va_arg(*ap, int), len);
	else if (c == 'i')
		ft_putnbr_fd(fd, va_arg(*ap, int), len);
	else if (c == 's')
		ft_putstr_fd(fd, va_arg(*ap, char *), len);
	else if (c == 'd')
		ft_putnbr_long(fd, va_arg(*ap, int), len);
	else if (c == 'u')
		ft_putnbr_unsigned(fd, va_arg(*ap, unsigned int), len);
	else if (c == 'p')
		ft_putnbr_void(fd, va_arg(*ap, unsigned long), len);
	else if (c == 'x')
		ft_putnbr_lower(fd, va_arg(*ap, unsigned int), len);
	else if (c == 'X')
		ft_putnbr_upper(fd, va_arg(*ap, unsigned int), len);
	return (0);
}

int	ft_printf(int fd, const char *format, ...)
{
	va_list	ap;
	size_t	i;
	char	*p;
	int		len;

	len = 0;
	i = 0;
	p = (char *)format;
	va_start (ap, format);
	if (!format)
		return (-1);
	while (p[i])
	{
		if (p[i] != '%')
			ft_putchar_fd(fd, p[i], &len);
		else
		{
			ft_check_letter(fd, p[i + 1], &ap, &len);
			i++;
		}
		i++;
	}
	va_end(ap);
	return (len);
}
