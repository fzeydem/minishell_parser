#include "minishell.h"

static void	free_redirs(t_redir *r)
{
	t_redir	*next;

	while (r)
	{
		next = r->next;
		free(r->target);
		free(r);
		r = next;
	}
}

static void	free_cmds(t_cmd *c)
{
	t_cmd	*next;
	size_t	i;

	while (c)
	{
		next = c->next;
		if (c->argv)
		{
			i = 0;
			while (c->argv[i])
			{
				free(c->argv[i]);
				i++;
			}
			free(c->argv);
		}
		free_redirs(c->redirs);
		free(c);
		c = next;
	}
}

void	free_pipeline(t_pipeline *p)
{
	if (!p)
		return ;
	free_cmds(p->cmds);
	free(p);
}
