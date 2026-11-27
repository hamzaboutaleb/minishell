/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oukhiar <oukhiar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/07 18:04:28 by hboutale          #+#    #+#             */
/*   Updated: 2025/06/07 17:16:31 by oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H
# include "./../g_var.h"
# include "./../tokenizer/tokenizer.h"
# include "./../utils/array/array.h"
# include "./../utils/get_next_line/get_next_line.h"
# include <fcntl.h>

typedef struct s_ast_node	t_ast_node;

typedef enum e_node_type
{
	NODE_COMMAND,
	NODE_PIPELINE,
	NODE_REDIR,
	NODE_HEREDOC,
	NODE_STRING,
	NODE_AND,
	NODE_OR,
	NODE_SUBSHELL
}							t_node_type;

typedef struct s_parser
{
	t_array					*tokens;
	size_t					pos;
	int						error;
}							t_parser;

typedef struct s_command_node
{
	char					*name;
	int						flag_exp;
	t_array					*args;
	t_array					*flag_exp_args;
}							t_command_node;

typedef struct s_string_node
{
	char					*value;
}							t_string_node;

typedef struct s_subshell
{
	t_ast_node				*child;
}							t_subshell;

typedef struct s_binary_node
{
	t_ast_node				*left;
	t_ast_node				*right;
}							t_binary_node;

typedef struct s_file_data
{
	int						flag;
	int						her_doc_fd;
	int						her_doc_flag_expand;
	int						in_or_out;
	char					*file_name;
}							t_file_data;

typedef struct s_redirection
{
	t_file_data				**file_data;
	t_ast_node				*child;
}							t_redirection;

typedef struct s_ast_node
{
	t_node_type				type;
	union					u_data
	{
		t_command_node		*command;
		t_string_node		*string;
		t_binary_node		*binary;
		t_subshell			*subshell;
		t_redirection		*redir;
	} data;
}							t_ast_node;

//---------------------------parser_utils
t_token						*p_peek(t_parser *parser);
t_token						*p_advance(t_parser *parser);
t_parser					*new_parser(t_array *tokens);
void						*checkerrortype(t_parser *p, t_token_type type);
void						p_consume(t_parser *parser, t_token_type type);
//----------------------------parser
t_parser					*new_parser(t_array *tokens);
t_ast_node					*parse(t_parser *parser);
t_ast_node					*p_and_or(t_parser *p);
t_ast_node					*p_pipe(t_parser *p);
t_ast_node					*command(t_parser *p);
t_ast_node					*p_subshell(t_parser *p);
t_ast_node					*p_redirection(t_ast_node *node_cmd, t_parser *p);
//---------------------------herdoc
void						read_from_here_doc(char *dile, char *path_name);
//----------------------------- Nodes
t_ast_node					*node_string(char *value);
t_ast_node					*node_command(char *value, int flag_export);
t_ast_node					*node_pipe(t_ast_node *left, t_ast_node *right);
t_ast_node					*node_subshell(t_ast_node *child);
t_ast_node					*node_and(t_ast_node *left, t_ast_node *right);
t_ast_node					*node_or(t_ast_node *left, t_ast_node *right);
t_ast_node					*node_redirection(t_ast_node *child,
								t_file_data **file_data);
void						print_ast(t_ast_node *ast);
//---------------------------------free
void						free_tree(t_ast_node *ast);
void						free_node(t_ast_node *ast);
void						ft_free(void **adress);
//----------------------------------for_expand inside heredoc
char						*get_name_in_tmp(void);
void						*free_previous(t_file_data **adress,
								t_ast_node *node);
void						herdoc_sig(int sig);
void						herdoc_case(t_parser *p, t_file_data *dtf);
int							getexitstatus(int status);
#endif
