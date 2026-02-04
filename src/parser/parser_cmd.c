#include "minishell.h"

static int	is_redir(t_toktype t)
{
	return (t == TOK_REDIR_IN || t == TOK_REDIR_OUT
		|| t == TOK_HEREDOC || t == TOK_APPEND);
}

static t_redir_type	redir_type(t_toktype t)
{
	if (t == TOK_REDIR_IN)
		return (R_IN);
	if (t == TOK_REDIR_OUT)
		return (R_OUT);
	if (t == TOK_HEREDOC)
		return (R_HEREDOC);
	return (R_APPEND);
}

static void	redir_add_back(t_redir **lst, t_redir *new_r)
{
	t_redir	*cur;

	if (!lst || !new_r)
		return ;
	if (!*lst)
	{
		*lst = new_r;
		return ;
	}
	cur = *lst;
	while (cur->next)
		cur = cur->next;
	cur->next = new_r;
}

static t_redir	*redir_new(t_redir_type type, char *target, int quoted)
{
	t_redir	*r;

	r = (t_redir *)malloc(sizeof(t_redir));
	if (!r)
	{
		free(target);
		return (NULL);
	}
	r->type = type;
	r->target = target;
	r->heredoc_quoted = quoted;
	r->next = NULL;
	return (r);
}

static void	free_redirs_local(t_redir *r)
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

static const char	*tok_display(t_token *t)
{
	if (!t)
		return ("newline");
	if (t->value && *t->value)
		return (t->value);
	return ("newline");
}

static int	parse_redir(t_token **cur, t_redir **redirs, t_err *err)
{
	t_token		*tok;
	t_token		*next;
	t_redir		*r;
	char		*dup;

	tok = *cur;
	next = tok->next;
	if (!next || next->type != TOK_WORD)
	{
		err_syntax(err, tok_display(next));
		return (0);
	}
	dup = ft_strdup(next->value);
	if (!dup)
	{
		err_set(err, "minishell: malloc error");
		return (0);
	}
	r = redir_new(redir_type(tok->type), dup, next->quoted);
	if (!r)
	{
		err_set(err, "minishell: malloc error");
		return (0);
	}
	redir_add_back(redirs, r);
	*cur = next->next;
	return (1);
}

t_cmd	*parse_command(t_token **cur, t_err *err)
{
	t_cmd		*cmd;
	t_strlist	*args;
	t_redir		*redirs;
	char		*dup;

	args = NULL;
	redirs = NULL;
	while (*cur && (*cur)->type != TOK_PIPE)
	{
		if ((*cur)->type == TOK_WORD)
		{
			dup = ft_strdup((*cur)->value);
			if (!dup)
			{
				err_set(err, "minishell: malloc error");
				strlist_free(args);
				free_redirs_local(redirs);
				return (NULL);
			}
			if (!strlist_add_back(&args, dup))
			{
				err_set(err, "minishell: malloc error");
				strlist_free(args);
				free_redirs_local(redirs);
				return (NULL);
			}
			*cur = (*cur)->next;
			continue ;
		}
		if (is_redir((*cur)->type))
		{
			if (!parse_redir(cur, &redirs, err))
			{
				strlist_free(args);
				free_redirs_local(redirs);
				return (NULL);
			}
			continue ;
		}
		*cur = (*cur)->next;
	}
	cmd = (t_cmd *)malloc(sizeof(t_cmd));
	if (!cmd)
	{
		err_set(err, "minishell: malloc error");
		strlist_free(args);
		free_redirs_local(redirs);
		return (NULL);
	}
	{
		int	has_args;

		has_args = (args != NULL);
		if (has_args)
			cmd->argv = strlist_to_array(args);
		else
			cmd->argv = NULL;
		if (has_args && !cmd->argv)
		{
			err_set(err, "minishell: malloc error");
			free_redirs_local(redirs);
			free(cmd);
			return (NULL);
		}
	}
	cmd->redirs = redirs;
	cmd->next = NULL;
	return (cmd);
}
