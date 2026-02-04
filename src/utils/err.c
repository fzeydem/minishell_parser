#include "minishell.h"

void	err_clear(t_err *err)
{
	if (!err)
		return ;
	free(err->msg);
	err->msg = NULL;
	err->code = 0;
}

void	err_set(t_err *err, const char *msg)
{
	if (!err)
		return ;
	free(err->msg);
	err->msg = NULL;
	if (msg)
		err->msg = ft_strdup(msg);
	err->code = 1;
}

static char	*join3(const char *a, const char *b, const char *c)
{
	char	*s;

	s = ft_strdup(a);
	if (!s)
		return (NULL);
	s = str_add_str(s, b);
	if (!s)
		return (NULL);
	s = str_add_str(s, c);
	return (s);
}

void	err_syntax(t_err *err, const char *tok)
{
	char	*msg;

	if (!tok || !*tok)
		tok = "newline";
	msg = join3("minishell: syntax error near unexpected token `", tok, "`");
	if (!msg)
	{
		err_set(err, "minishell: syntax error");
		return ;
	}
	free(err->msg);
	err->msg = msg;
	err->code = 2;
}

void	err_unclosed_quote(t_err *err, char quote)
{
	char	q[2];
	char	*msg;

	q[0] = quote;
	q[1] = '\0';
	msg = join3("minishell: syntax error: unexpected EOF while looking for matching `", q, "`");
	if (!msg)
	{
		err_set(err, "minishell: syntax error: unexpected EOF while looking for matching quote");
		return ;
	}
	free(err->msg);
	err->msg = msg;
	err->code = 2;
}
