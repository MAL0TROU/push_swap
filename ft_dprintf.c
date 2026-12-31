/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_dprintf.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 21:36:41 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/31 10:53:18 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_dprintf.h"

static int	ft_ischarset(int c)
{
	char	*charset;

	charset = CHARSET;
	while (*charset)
	{
		if (*charset == (char)c)
			return (1);
		charset++;
	}
	return (0);
}

static int	parse(int fd, char *format, va_list *ap)
{
	if (*(format + 1) == INT || *(format + 1) == DEC_INT)
		return (ft_dllputnbr(fd, va_arg(*ap, int)));
	else if (*(format + 1) == CHAR)
		return (ft_dputchar(fd, va_arg(*ap, int)));
	else if (*(format + 1) == UINT)
		return (ft_duiputnbr_base(fd, va_arg(*ap, unsigned int), DEC_BASE));
	else if (*(format + 1) == STRING)
		return (ft_dputstr(fd, va_arg(*ap, char *)));
	else if (*(format + 1) == PTR)
		return (ft_dputptr(fd, va_arg(*ap, unsigned long)));
	else if (*(format + 1) == LHEX)
		return (ft_duiputnbr_base(fd, va_arg(*ap, unsigned int), LHEX_BASE));
	else if (*(format + 1) == UHEX)
		return (ft_duiputnbr_base(fd, va_arg(*ap, unsigned int), UHEX_BASE));
	else if (*(format + 1) == FLOAT)
		return (ft_dfputnbr(fd, va_arg(*ap, double), FLOAT_PREC));
	else if (*(format + 1) == SIZE_T)
		return (ft_dulputnbr_base(fd, va_arg(*ap, size_t), DEC_BASE));
	else if (*(format + 1) == PERCENT)
		return (ft_dputchar(fd, '%'));
	return (-1);
}

static int	print(int fd, char **format, va_list *ap)
{
	int	ret;

	ret = -1;
	if (**format == '%' && *(*format + 1) && ft_ischarset(*(*format + 1)))
	{
		ret = parse(fd, *format, ap);
		*format += 2;
	}
	else if (**format == '%' && !*(*format + 1))
		ret = -1;
	else if (**format)
		ret = ft_dputchar(fd, *((*format)++));
	return (ret);
}

int	ft_dprintf(int fd, const char *format, ...)
{
	va_list	ap;
	int		bytes;
	int		ret;

	bytes = 0;
	if (!format || fd < 0)
		return (-1);
	va_start(ap, format);
	while (*format)
	{
		ret = print(fd, (char **)&format, &ap);
		if (ret == -1)
		{
			va_end(ap);
			return (ret);
		}
		bytes += ret;
	}
	va_end(ap);
	return (bytes);
}
