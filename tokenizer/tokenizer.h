/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oukhiar <oukhiar@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/18 10:36:39 by hboutale          #+#    #+#             */
/*   Updated: 2025/06/08 11:53:45 by oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TOKENIZER_H
# define TOKENIZER_H

# include "../utils/array/array.h"
# include "../utils/libft/libft.h"
# include "../utils/string_builder/string_builder.h"
# include <readline/history.h>
# include <readline/readline.h>
# include <stdio.h>
# include <stdlib.h>

typedef enum e_token_type
{
	STRING,
	GREATER,
	LESS,
	PIPE,
	APPEND,
	HERE_DOC,
	AND,
	OR,
	END_FILE,
	LPAREN,
	RPAREN
}					t_token_type;

typedef struct s_token
{
	char			*value;
	int				flag_expand;
	int				flag_qoute;
	t_token_type	type;
}					t_token;

typedef struct s_tokenizer
{
	char			*input;
	size_t			index;
	size_t			start;
	t_array			*tokens;
	int				error;
}					t_tokenizer;

t_tokenizer			*tokenizer_create(void);
void				tokenizer_destroy(t_tokenizer *tokenizer);
t_token				*tokenizer_next(t_tokenizer *tokenizer);
t_array				*tokenize(t_tokenizer *tokenizer);
void				should_expand(t_sb *sb, t_tokenizer *tokenizer, int *flag);
char				peek(t_tokenizer *tokenizer);
void				handle_word(t_sb *sb, t_tokenizer *tokenizer);
void				handle_double_qoute(t_sb *sb, t_tokenizer *tokenizer,
						int *flag, int *flag_qoute);
t_token				*new_token(t_token_type type, char *value, \
								int flag, int flag_qoute);
void				handle_single_qoute(t_sb *sb, t_tokenizer *tokenizer, \
													int *flag_qoute);
char				advance(t_tokenizer *tokenizer);
char				peek(t_tokenizer *tokenizer);
int					match(t_tokenizer *tokenizer, char c);
char				prev(t_tokenizer *tokenizer);
void				handle_word(t_sb *sb, t_tokenizer *tokenizer);
t_token				*tokenize_string(t_tokenizer *tk);
t_token				*tokenizer_next(t_tokenizer *tokenizer);
// void	free_token(void *v);
#endif
