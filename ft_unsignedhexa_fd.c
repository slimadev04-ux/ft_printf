/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_unsignedhexa_fd.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabrinalima <sabrinalima@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:56:29 by sabrinalima       #+#    #+#             */
/*   Updated: 2026/11/28 17:34:49 by sabrinalima      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_unsignedhexa(unsigned int n, int fd, int upper)
{
	char	*hex;
	int		count;

	count = 0;
	if (upper == 1)
		hex = "0123456789ABCDEF";
	else
		hex = "0123456789abcdef";
	if (n >= 16)
		count += ft_unsignedhexa(n / 16, fd, upper);
	count += ft_putchar_fd(hex[n % 16], fd);
	return (count);
}
