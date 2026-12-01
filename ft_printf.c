/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabrinalima <sabrinalima@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 12:38:42 by sabrinalima       #+#    #+#             */
/*   Updated: 2026/11/28 17:33:55 by sabrinalima      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	print_conversion(char specifier, va_list *args);

int	ft_printf(const char *str, ...)
{
	int		i;
	int		count;
	va_list	arg;

	i = 0;
	count = 0;
	va_start(arg, str);
	while (str[i])
	{
		if (str[i] == '%' && str[i + 1])
		{
			count += print_conversion(str[i + 1], &arg);
			i += 2;
		}
		else
		{
			count += write(1, &str[i], 1);
			i++;
		}
	}
	va_end(arg);
	return (count);
}

int	print_conversion(char specifier, va_list *args)
{
	if (specifier == 'd')
		return (ft_putnbr_fd(va_arg(*args, int), 1));
	else if (specifier == 's')
		return (ft_putstr_fd(va_arg(*args, char *), 1));
	else if (specifier == '%')
		return (ft_putchar_fd('%', 1));
	else if (specifier == 'c')
		return (ft_putchar_fd(va_arg(*args, int), 1));
	else if (specifier == 'i')
		return (ft_putnbr_fd(va_arg(*args, int), 1));
	else if (specifier == 'u')
		return (ft_unsigned_fd(va_arg(*args, unsigned int), 1));
	else if (specifier == 'x' || specifier == 'X')
	{
		if (specifier == 'X')
			return (ft_unsignedhexa(va_arg(*args, unsigned int), 1, 1));
		return (ft_unsignedhexa(va_arg(*args, unsigned int), 1, 0));
	}
	else if (specifier == 'p')
		return (ft_putptr_fd(va_arg(*args, void *), 1));
	return (0);
}

int	main(void)
{
	int	count;

	count = ft_printf("Nome: Sabrina | Idade: 25 | Desconto: %%\n");
	ft_printf("Count: %d\n", count);
	return (0);
}
