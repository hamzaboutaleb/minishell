NAME = minishell
CC = cc

CFLAGS = -Wall -Werror -Wextra -g

SRCS =  main.c\
	tokenizer/tokenizer1.c\
	tokenizer/tokenizer2.c\
	tokenizer/tokenizer.c\
	execution/execution.c\
	execution/execution1.c\
	parser/nodes.c\
	parser/parser.c\
	parser/parser1.c\
	parser/parser_utils.c\
	parser/redirection_parser.c\
	parser/redirection_parser1.c\
	parser/tree_cleaning.c\
	parser/other_free.c\
	parser/herdoc_handler.c\
	utils/array/array.c\
	utils/string_builder/string_builder.c\
	utils/string_builder/string_builder1.c\
	execution/wildcards_handler.c\
	execution/wildcards_handler1.c\
	execution/signals.c\
	execution/cases_node_from_tree_dir/command_handling.c\
	execution/cases_node_from_tree_dir/handle_expand_inside_herdoc.c\
	execution/cases_node_from_tree_dir/handle_expand_inside_herdoc1.c\
	execution/cases_node_from_tree_dir/command_handling_utils.c\
	execution/cases_node_from_tree_dir/and_or_handling.c\
	execution/cases_node_from_tree_dir/handle_pipe_node.c\
	execution/cases_node_from_tree_dir/handle_redirection.c\
	execution/cases_node_from_tree_dir/handle_redirection1.c\
	execution/builtins_command_dir/builtins_check_and_handling.c\
	execution/builtins_command_dir/echo_implementation.c\
	execution/builtins_command_dir/unset_implementation.c\
	execution/builtins_command_dir/pwd_implementation.c\
	execution/builtins_command_dir/cd_implementation.c\
	execution/builtins_command_dir/exit_implementation.c\
	execution/builtins_command_dir/export_implementation.c\
	execution/builtins_command_dir/export_implementation1.c\
	execution/builtins_command_dir/export_implementation2.c\
	execution/builtins_command_dir/export_geter.c\
	execution/builtins_command_dir/env_geter.c\
	execution/functions_for_error_case.c\
	execution/expand_handler.c\
	execution/expand_handler1.c\
	execution/expand_handler2.c

OBJS = $(SRCS:.c=.o)
LIBFT_DIR = utils/libft
GET_LINE_DIE = utils/get_next_line

%.o : %.c
	${CC} ${CFLAGS} -c $< -o $@

all: libft get_next_line ${NAME}

libft:
	$(MAKE) -C $(LIBFT_DIR)

get_next_line:
	$(MAKE) -C $(GET_LINE_DIE)

$(NAME): $(OBJS)
	$(CC) $(OBJS) utils/libft/libft.a utils/get_next_line/get_next_line.a -o ${NAME} -lreadline

clean:
	$(MAKE) -C $(LIBFT_DIR) clean
	$(MAKE) -C $(GET_LINE_DIE) clean
	rm -rf ${OBJS}

fclean: clean
	$(MAKE) -C $(LIBFT_DIR) fclean
	$(MAKE) -C $(GET_LINE_DIE) fclean
	rm -rf ${NAME}

re: fclean all


#Bleach OST : Soundscape to Ardor - tybw version
