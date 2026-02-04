#include "minishell.h"

t_cmd	*parse_command(t_token **cur, t_err *err);

static void	cmd_add_back(t_cmd **lst, t_cmd *new_cmd)
{
	t_cmd	*cur;

	if (!lst || !new_cmd)
		return ;
	if (!*lst)
	{
		*lst = new_cmd;
		return ;
	}
	cur = *lst;
	while (cur->next)
		cur = cur->next;
	cur->next = new_cmd;
}

static const char	*tok_display(t_token *t)
{
	if (!t)
		return ("newline");
	if (t->value && *t->value)
		return (t->value);
	return ("newline");
}

t_pipeline	*parse(t_token *toks, t_err *err)
{
	t_pipeline	*p;
	t_token		*cur;
	t_cmd		*cmd;

	if (!toks)
		return (NULL);
	if (toks->type == TOK_PIPE)
	{
		err_syntax(err, "|");
		return (NULL);
	}
	p = (t_pipeline *)malloc(sizeof(t_pipeline));
	if (!p)
	{
		err_set(err, "minishell: malloc error");
		return (NULL);
	}
	p->cmds = NULL;
	cur = toks;
	while (cur)
	{
		cmd = parse_command(&cur, err);
		if (!cmd)
		{
			free_pipeline(p);
			return (NULL);
		}
		cmd_add_back(&p->cmds, cmd);
		if (cur && cur->type == TOK_PIPE)
		{
			cur = cur->next;
			if (!cur || cur->type == TOK_PIPE)
			{
				err_syntax(err, tok_display(cur));
				free_pipeline(p);
				return (NULL);
			}
		}
	}
	return (p);
}
