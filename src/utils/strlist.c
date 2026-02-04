#include "minishell.h"

int	strlist_add_back(t_strlist **lst, char *s)
{
	t_strlist	*node;
	t_strlist	*cur;

	if (!lst || !s)
		return (0);
	node = (t_strlist *)malloc(sizeof(t_strlist));
	if (!node)
	{
		free(s);
		return (0);
	}
	node->s = s;
	node->next = NULL;
	if (!*lst)
	{
		*lst = node;
		return (1);
	}
	cur = *lst;
	while (cur->next)
		cur = cur->next;
	cur->next = node;
	return (1);
}

static size_t	strlist_len(t_strlist *lst)
{
	size_t	len;

	len = 0;
	while (lst)
	{
		len++;
		lst = lst->next;
	}
	return (len);
}

char	**strlist_to_array(t_strlist *lst)
{
	char		**arr;
	size_t		len;
	size_t		i;
	t_strlist	*next;

	len = strlist_len(lst);
	arr = (char **)malloc(sizeof(char *) * (len + 1));
	if (!arr)
	{
		strlist_free(lst);
		return (NULL);
	}
	i = 0;
	while (lst)
	{
		arr[i++] = lst->s;
		next = lst->next;
		free(lst);
		lst = next;
	}
	arr[i] = NULL;
	return (arr);
}

void	strlist_free(t_strlist *lst)
{
	t_strlist	*next;

	while (lst)
	{
		next = lst->next;
		free(lst->s);
		free(lst);
		lst = next;
	}
}
