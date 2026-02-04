#include "minishell.h"

static int	is_space(char c)
{
	return (c == ' ' || c == '\t');
}

static int	is_metachar(char c)
{
	return (c == '|' || c == '<' || c == '>');
}

static int	is_name_start(char c)
{
	return (ft_isalpha(c) || c == '_');
}

static int	is_name_char(char c)
{
	return (ft_isalnum(c) || c == '_');
}

static int	expand_dollar(const char *line, size_t *i, t_err *err, char **out)
{
	char	*val;
	char	*tmp;
	size_t	j;
	int		status;

	status = 0;
	if (err)
		status = err->last_status;
	if (line[*i + 1] == '?')
	{
		tmp = ft_itoa(status);
		if (!tmp)
		{
			err_set(err, "minishell: malloc error");
			return (0);
		}
		*out = str_add_str(*out, tmp);
		free(tmp);
		if (!*out)
		{
			err_set(err, "minishell: malloc error");
			return (0);
		}
		*i += 2;
		return (*out != NULL);
	}
	if (!is_name_start(line[*i + 1]))
	{
		*out = str_add_char(*out, '$');
		if (!*out)
		{
			err_set(err, "minishell: malloc error");
			return (0);
		}
		(*i)++;
		return (*out != NULL);
	}
	j = *i + 1;
	while (is_name_char(line[j]))
		j++;
	tmp = ft_substr(line, *i + 1, j - (*i + 1));
	if (!tmp)
	{
		err_set(err, "minishell: malloc error");
		return (0);
	}
	val = getenv(tmp);
	free(tmp);
	if (val)
		*out = str_add_str(*out, val);
	if (val && !*out)
	{
		err_set(err, "minishell: malloc error");
		return (0);
	}
	*i = j;
	return (*out != NULL);
}

static int	read_single(const char *line, size_t *i, t_err *err, char **out)
{
	size_t	j;

	j = *i + 1;
	while (line[j] && line[j] != '\'')
		j++;
	if (line[j] != '\'')
	{
		err_unclosed_quote(err, '\'');
		return (0);
	}
	while (*i + 1 < j)
	{
		*out = str_add_char(*out, line[*i + 1]);
		if (!*out)
		{
			err_set(err, "minishell: malloc error");
			return (0);
		}
		(*i)++;
	}
	*i = j + 1;
	return (1);
}

static int	read_double(const char *line, size_t *i, t_err *err, char **out)
{
	(*i)++;
	while (line[*i] && line[*i] != '"')
	{
		if (line[*i] == '$')
		{
			if (!expand_dollar(line, i, err, out))
				return (0);
			continue ;
		}
		*out = str_add_char(*out, line[*i]);
		if (!*out)
		{
			err_set(err, "minishell: malloc error");
			return (0);
		}
		(*i)++;
	}
	if (line[*i] != '"')
	{
		err_unclosed_quote(err, '"');
		return (0);
	}
	(*i)++;
	return (1);
}

t_token	*lex_word(const char *line, size_t *i, t_err *err)
{
	char	*out;
	int		quoted;

	out = ft_strdup("");
	if (!out)
	{
		err_set(err, "minishell: malloc error");
		return (NULL);
	}
	quoted = 0;
	while (line[*i] && !is_space(line[*i]) && !is_metachar(line[*i]))
	{
		if (line[*i] == '\'')
		{
			quoted = 1;
			if (!read_single(line, i, err, &out))
			{
				free(out);
				return (NULL);
			}
			continue ;
		}
		if (line[*i] == '"')
		{
			quoted = 1;
			if (!read_double(line, i, err, &out))
			{
				free(out);
				return (NULL);
			}
			continue ;
		}
		if (line[*i] == '$')
		{
			if (!expand_dollar(line, i, err, &out))
			{
				free(out);
				return (NULL);
			}
			continue ;
		}
		if (line[*i] == '\\' || line[*i] == ';')
		{
			char	tok[2];

			tok[0] = line[*i];
			tok[1] = '\0';
			err_syntax(err, tok);
			free(out);
			return (NULL);
		}
		out = str_add_char(out, line[*i]);
		if (!out)
		{
			err_set(err, "minishell: malloc error");
			return (NULL);
		}
		(*i)++;
	}
	return (token_new(TOK_WORD, out, quoted));
}
