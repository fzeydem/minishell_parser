#include "libft.h"
# include <stdlib.h>

static size_t	int_len(int n)
{
	size_t	len;
	long	nb;

	len = 0;
	nb = n;
	if (nb <= 0)
	{
		len++;
		nb = -nb;
	}
	while (nb > 0)
	{
		len++;
		nb /= 10;
	}
	return (len);
}

char	*ft_itoa(int n)
{
	char	*str;
	size_t	len;
	long	nb;

	len = int_len(n);
	str = (char *)malloc(len + 1);
	if (!str)
		return (NULL);
	str[len] = '\0';
	nb = n;
	if (nb < 0)
		nb = -nb;
	if (n == 0)
		str[0] = '0';
	while (nb > 0)
	{
		str[--len] = (char)('0' + (nb % 10));
		nb /= 10;
	}
	if (n < 0)
		str[0] = '-';
	return (str);
}
