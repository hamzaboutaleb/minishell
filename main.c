/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oukhiar <oukhiar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/18 10:32:58 by hboutale          #+#    #+#             */
/*   Updated: 2025/06/08 12:02:06 by oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./execution/minishell.h"
#include "./tokenizer/tokenizer.h"
#include <readline/history.h>
#include "./parser/parser.h"

t_g_var	g_var;

void	cleanincludingtree(t_tokenizer *tokenizer, t_parser *p, t_ast_node *ast)
{
	array_destroy(tokenizer->tokens, &free_element);
	free_tree(ast);
	free(tokenizer);
	free(p);
}

void	ft_clean(t_tokenizer *tokenizer, t_parser *p)
{
	if (tokenizer)
	{
		if (tokenizer->tokens->len)
			array_destroy(tokenizer->tokens, &free_element);
		free(tokenizer);
	}
	if (p)
		free(p);
}

void	set_status(int status, char ***env)
{
	char	*status_code;
	char	*line_to_add;

	status_code = ft_itoa(status);
	line_to_add = ft_strjoin("?=", status_code);
	if (!check_if_existing_line("?=", *env))
		add_line(line_to_add, env, 0);
	else
		change_line(line_to_add, env, 1);
	free(status_code);
	free(line_to_add);
}



void	main_loop(t_shell *sh, char **cp_env, char **cp_exp)
{
	while (1)
	{
		init_shell(sh);
		set_status(g_var.exit_status, &cp_env);
		if (sh->tokenizer->error || !sh->tokens || !sh->tokens->len)
		{
			ft_clean(sh->tokenizer, NULL);
			continue ;
		}
		sh->parser = new_parser(sh->tokens);
		sh->ast = parse(sh->parser);
		if (sh->parser->error)
		{
			if (g_var.exit_status != 130)
				g_var.exit_status = 2;
			ft_clean(sh->tokenizer, sh->parser);
			continue ;
		}
		g_var.exit_status = executetreeofcmd(sh->ast, sh->fds, &cp_env,
				&cp_exp);
		cleanincludingtree(sh->tokenizer, sh->parser, sh->ast);
	}
}

int	main(int ac __attribute__((unused)), char **av __attribute__((unused)),
		char **env)
{
	t_shell	sh;
	char	**cp_env;
	char	**cp_exp;

	cp_exp = get_cp_exp(env);
	cp_env = get_cp(env);
	main_loop(&sh, cp_env, cp_exp);
}
