#include "minishell.h"

char	*str_add_char(char *s, char c)
{
	char	*new_s;
	size_t	len;

	if (!s)
		len = 0;
	else
		len = ft_strlen(s);
	new_s = (char *)malloc(len + 2);
	if (!new_s)
	{
		free(s);
		return (NULL);
	}
	if (s)
		ft_memcpy(new_s, s, len);
	new_s[len] = c;
	new_s[len + 1] = '\0';
	free(s);
	return (new_s);
}

char	*str_add_str(char *s, const char *add)
{
	char	*new_s;
	size_t	len;
	size_t	add_len;

	if (!add)
		return (s);
	if (!s)
		len = 0;
	else
		len = ft_strlen(s);
	add_len = ft_strlen(add);
	new_s = (char *)malloc(len + add_len + 1);
	if (!new_s)
	{
		free(s);
		return (NULL);
	}
	if (s)
		ft_memcpy(new_s, s, len);
	ft_memcpy(new_s + len, add, add_len);
	new_s[len + add_len] = '\0';
	free(s);
	return (new_s);
}
