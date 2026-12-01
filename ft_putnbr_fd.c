/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabrinalima <sabrinalima@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 11:33:03 by sabrinalima       #+#    #+#             */
/*   Updated: 2026/11/28 18:22:09 by sabrinalima      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	putnbr(long num, int fd)
{
	int	count;

	count = 0;
	if (num / 10 != 0)
		count += putnbr(num / 10, fd);
	count++;
	ft_putchar_fd((num % 10) + '0', fd);
	return (count);
}

int	ft_putnbr_fd(int n, int fd)
{
	long	num;
	int		count;

	num = n;
	count = 0;
	if (num < 0)
	{
		ft_putchar_fd('-', fd);
		num = -num;
		count++;
	}
	count += putnbr(num, fd);
	return (count);
}
