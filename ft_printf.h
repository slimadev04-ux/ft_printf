/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabrinalima <sabrinalima@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 12:25:59 by sabrinalima       #+#    #+#             */
/*   Updated: 2026/11/28 17:30:23 by sabrinalima      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <unistd.h>
# include <stdarg.h>

int	ft_printf(const char *str, ...);

int	ft_putchar_fd(char c, int fd);
int	ft_putstr_fd(char *s, int fd);
int	ft_putnbr_fd(int n, int fd);

int	ft_unsigned_fd(unsigned int n, int fd);
int	ft_unsignedhexa(unsigned int n, int fd, int upper);
int	ft_putptr_fd(void *ptr, int fd);
int	ft_unsignedlonghexa_fd(unsigned long n, int fd);

#endif