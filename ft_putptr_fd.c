/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putptr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabrinalima <sabrinalima@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 16:29:29 by sabrinalima       #+#    #+#             */
/*   Updated: 2026/11/28 17:34:36 by sabrinalima      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putptr_fd(void *ptr, int fd)
{
	int				count;
	unsigned long	address;

	count = 0;
	if (ptr == NULL)
		return (ft_putstr_fd("(nil)", fd));
	address = (unsigned long)ptr;
	count += ft_putchar_fd('0', fd);
	count += ft_putchar_fd('x', fd);
	count += ft_unsignedlonghexa_fd(address, fd);
	return (count);
}

int	ft_unsignedlonghexa_fd(unsigned long n, int fd)
{
	char	*hexlong;
	int		count;

	hexlong = "0123456789abcdef";
	count = 0;
	if (n >= 16)
		count += ft_unsignedlonghexa_fd(n / 16, fd);
	count += write(fd, &hexlong[n % 16], 1);
	return (count);
}
