/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oukhiar <oukhiar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/19 13:30:05 by oukhiar           #+#    #+#             */
/*   Updated: 2025/06/07 22:06:26 by oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H
# include "../parser/parser.h"
# include "../tokenizer/tokenizer.h"
# include <dirent.h>
# include <errno.h>
# include <fcntl.h>
# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <unistd.h>

typedef struct s_in_out
{
	int			in;
	int			out;
	int			flag_sig;
}				t_in_out;

typedef struct s_shell
{
	t_tokenizer	*tokenizer;
	t_parser	*parser;
	t_array		*tokens;
	t_in_out	fds;
	t_ast_node	*ast;
}				t_shell;

int				executetreeofcmd(t_ast_node *root, t_in_out fds, char ***my_env,
					char ***my_exp);
int				handlecmd(t_ast_node *root, t_in_out fds, char ***my_env,
					char ***my_exp);
int				handlepipe(t_ast_node *root, t_in_out fds, char ***my_env,
					char ***my_exp);
int				handleor(t_ast_node *root, t_in_out fds, char ***my_env,
					char ***my_exp);
int				handleand(t_ast_node *root, t_in_out fds, char ***my_env,
					char ***my_exp);
int				handleredirection(t_ast_node *root, t_in_out fds,
					char ***my_env, char ***my_exp);
void			redirectin_out(t_in_out fds);
int				handlepipe(t_ast_node *root, t_in_out fds, char ***my_env,
					char ***my_exp);
int				parent_procces(int left_pid, int right_pid, int *p_fd,
					int flag_sig);
void			left_child(t_ast_node *root, t_in_out fds, char ***my_env,
					char ***my_exp);
void			right_child(t_ast_node *root, t_in_out fds, char ***my_env,
					char ***my_exp);
int				maybe_fork_for_redirect(t_ast_node *node, t_in_out fds,
					char ***env, char ***exp);
int				handleexport(t_array *args, char ***env, char ***exp);
int				handleecho(t_array *args);
int				handleunset(t_array *args, char ***my_env, char ***my_exp);
int				handlepwd(char **env);
int				handlecd(t_array *args, char ***env, char ***exp);
void			handleexit(t_ast_node *root, char ***env, char ***exp);
int				handleenv(char ***my_env);
int				get_how_much_line(char **env);
char			**get_cp(char **src);
void			add_double_quotes(char **adress);
char			**get_cp_exp(char **env);
size_t			get_len_until_char(char *str, char c);
char			**get_command(char *str, char ***my_env);
void			exec_cmd(t_ast_node *root, char ***my_env);
int				checkbuiltincmd(char *str);
int				ft_getexitstatus(int status);
int				caseforkfaild(int p_fd[2]);
int				casepipefaild(void);
void			*casemallocfaild(void **ptr);
void			commandnotfound(t_ast_node *root, char **my_env,
					char *message_error);
//-------------------------------------------------expand
int				check_dollar_sign(t_ast_node *node, char **env);
char			*extract_var_name_from(const char *str, size_t *index);
void			change_line(char *line_add, char ***update, int flag);
char			*handle_variable(char *var_name, char **env);
int				expand_inside_herdoc_if(int old_fd, char **env,
					int flag_expand);
void			add_line(char *line, char ***update_var, int flag);
char			*expand_argument(const char *arg, char **env);
char			*get_value_from_env(char *var_line);
size_t			get_len_until_char(char *str, char c);
void			free_element(void *element);
t_array			*copy_array_from(t_array *args, size_t from, int flag);
char			*append_prev_with_current(char *previous, char *current);
t_array			*remove_emptyexpant(t_array *arr_of_arg, t_array *arr_of_flag);
void			check_dollar_sign_in_arg(t_ast_node *node, char **env);
void			remove_from_args(t_ast_node *node, size_t from);
void			get_main_cmd_from_args(t_ast_node *node, char **env, int *ret);
void			check_dollar_sign_in_main_cmd(t_ast_node *node, char **env,
					int *ret);
int				check_dollar_sign(t_ast_node *node, char **env);
//--------------------------------------------------increment shell level
void			increment_shell_level(char ***env, const char *line_name);
//-----------------------------------------------wildcards
t_array			*get_content_from_cwd(void);
void			get_all_without_matching(t_array *content_dir,
					t_array *array_ret);
void			check_wildcards(t_array **args);
void			setup_signals(void);
void			search_from_last(t_array *content_dir, t_array *array_ret,
					char *specified);
void			search_from_begin(t_array *content_dir, t_array *array_ret,
					char *specified);
void			search_from_midle(t_array *content_dir, t_array *array_ret,
					char *specified);
t_array			*get_target_content(char *specified, int flag);
t_array			*insert_new_values(t_array *array, t_array *new_values,
					size_t pos_to_add);
void			handle_wildcards(t_array **args, size_t index);
void			check_wildcards(t_array **args);
void			child_sig(int sig);
void			ft_single_quotes(t_sb *sb, char *str, size_t *index);
void			ft_dollar_sign(t_sb *sb, char *str, size_t *index, char **env);
void			ft_double_qoutes(t_sb *sb, char *str, size_t *index,
					char **env);
int				open_in_file(t_ast_node *root, size_t index);
void			closeprevious_fd(int fd, int std);
int				open_out_file(t_ast_node *root, size_t index);

void			add_line(char *line, char ***update_var, int flag);
int				check_if_first_digit(char c, int flag, size_t *index);
int				is_valide_name(char *var_name);
void			join_content_of_target_var(char *to_add, char ***env,
					char ***exp);
void			change_line(char *line_add, char ***update, int flag);
int				check_if_existing_line(char *name, char **env);
void			not_a_valide_name(char *name);
char			*get_line(char **buf, char *name, int flag);
int				handleexport(t_array *args, char ***env, char ***exp);
int				print_export(char **exp);
void			child_sig2(int sig);
void			child_sig(int sig);
void			init_shell(t_shell *sh);
#endif
