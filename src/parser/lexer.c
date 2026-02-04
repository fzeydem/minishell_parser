#include "minishell.h"

static int	is_space(char c)
{
	return (c == ' ' || c == '\t');
}

static int	is_metachar(char c)
{
	return (c == '|' || c == '<' || c == '>');
}

static int	is_forbidden(char c)
{
	return (c == '\\' || c == ';');
}

static t_token	*lex_operator(const char *line, size_t *i)
{
	if (line[*i] == '|')
	{
		(*i)++;
		return (token_new(TOK_PIPE, ft_strdup("|"), 0));
	}
	if (line[*i] == '<')
	{
		if (line[*i + 1] == '<')
		{
			*i += 2;
			return (token_new(TOK_HEREDOC, ft_strdup("<<"), 0));
		}
		(*i)++;
		return (token_new(TOK_REDIR_IN, ft_strdup("<"), 0));
	}
	if (line[*i] == '>')
	{
		if (line[*i + 1] == '>')
		{
			*i += 2;
			return (token_new(TOK_APPEND, ft_strdup(">>"), 0));
		}
		(*i)++;
		return (token_new(TOK_REDIR_OUT, ft_strdup(">"), 0));
	}
	return (NULL);
}

t_token	*lex_word(const char *line, size_t *i, t_err *err);

t_token	*lex(const char *line, t_err *err)
{
	size_t		i;
	t_token		*toks;
	t_token		*tok;

	if (!line)
		return (NULL);
	i = 0;
	toks = NULL;
	while (line[i])
	{
		while (line[i] && is_space(line[i]))
			i++;
		if (!line[i])
			break ;
		if (is_forbidden(line[i]))
		{
			char	tok[2];

			tok[0] = line[i];
			tok[1] = '\0';
			err_syntax(err, tok);
			free_tokens(toks);
			return (NULL);
		}
		if (is_metachar(line[i]))
			tok = lex_operator(line, &i);
		else
			tok = lex_word(line, &i, err);
		if (!tok)
		{
			if (err && err->code == 0)
				err_set(err, "minishell: malloc error");
			free_tokens(toks);
			return (NULL);
		}
		token_add_back(&toks, tok);
	}
	return (toks);
}
