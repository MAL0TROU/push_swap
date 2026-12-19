/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 21:36:41 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/19 12:38:49 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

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

static int	parse(char *format, va_list *ap)
{
	if (*(format + 1) == INT || *(format + 1) == DEC_INT)
		return (ft_llputnbr(va_arg(*ap, int)));
	else if (*(format + 1) == CHAR)
		return (ft_putchar(va_arg(*ap, int)));
	else if (*(format + 1) == UINT)
		return (ft_uiputnbr_base(va_arg(*ap, unsigned int), DEC_BASE));
	else if (*(format + 1) == STRING)
		return (ft_putstr(va_arg(*ap, char *)));
	else if (*(format + 1) == PTR)
		return (ft_putptr(va_arg(*ap, unsigned long)));
	else if (*(format + 1) == LHEX)
		return (ft_uiputnbr_base(va_arg(*ap, unsigned long), LHEX_BASE));
	else if (*(format + 1) == UHEX)
		return (ft_uiputnbr_base(va_arg(*ap, unsigned long), UHEX_BASE));
	else if (*(format + 1) == UHEX)
		return (ft_fputnbr(va_arg(*ap, double), FLOAT_PREC));
	else if (*(format + 1) == PERCENT)
		return (ft_putchar('%'));
	return (-1);
}

static int	print(char **format, va_list *ap)
{
	int	ret;

	ret = -1;
	if (**format == '%' && *(*format + 1) && ft_ischarset(*(*format + 1)))
	{
		ret = parse(*format, ap);
		*format += 2;
	}
	else if (**format == '%' && !*(*format + 1))
		ret = -1;
	else if (**format)
		ret = ft_putchar(*((*format)++));
	return (ret);
}

int	ft_printf(const char *format, ...)
{
	va_list	ap;
	int		bytes;
	int		ret;

	bytes = 0;
	if (!format)
		return (-1);
	va_start(ap, format);
	while (*format)
	{
		ret = print((char **)&format, &ap);
		if (ret == -1)
			return (ret);
		bytes += ret;
	}
	va_end(ap);
	return (bytes);
}
