#include "minishell.h"
# include <stdio.h>

static void	print_redirs(t_redir *r)
{
	while (r)
	{
		if (r->type == R_IN)
			printf("  redir < %s\n", r->target);
		else if (r->type == R_OUT)
			printf("  redir > %s\n", r->target);
		else if (r->type == R_APPEND)
			printf("  redir >> %s\n", r->target);
		else if (r->type == R_HEREDOC)
			printf("  redir << %s (quoted=%d)\n",
				r->target, r->heredoc_quoted);
		r = r->next;
	}
}

static void	print_cmds(t_cmd *c)
{
	int	i;

	while (c)
	{
		printf("cmd:\n");
		if (c->argv)
		{
			i = 0;
			while (c->argv[i])
			{
				printf("  argv[%d]=%s\n", i, c->argv[i]);
				i++;
			}
		}
		print_redirs(c->redirs);
		c = c->next;
	}
}

static void	run_case(const char *line, int last_status)
{
	t_err	err;
	t_token	*toks;
	t_pipeline	*p;

	err.code = 0;
	err.msg = NULL;
	err.last_status = last_status;
	printf("INPUT: %s\n", line);
	toks = lex(line, &err);
	if (!toks)
	{
		if (err.msg)
			printf("ERR: %s\n", err.msg);
		else
			printf("ERR: lex failed\n");
		free(err.msg);
		printf("---\n");
		return ;
	}
	p = parse(toks, &err);
	if (!p)
	{
		if (err.msg)
			printf("ERR: %s\n", err.msg);
		else
			printf("ERR: parse failed\n");
		free_tokens(toks);
		free(err.msg);
		printf("---\n");
		return ;
	}
	print_cmds(p->cmds);
	free_pipeline(p);
	free_tokens(toks);
	free(err.msg);
	printf("---\n");
}

int	main(void)
{
	run_case("echo hello | cat", 42);
	run_case("cat << 'EOF'", 0);
	run_case("echo \"$USER\"", 0);
	run_case("echo 'a | b'", 0);
	run_case("echo $?$", 127);
	run_case("|", 0);
	run_case("cat >", 0);
	return (0);
}
