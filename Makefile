NAME = minishell

# === SRCS === #
SRC = main.c \
	pars/builting_utils.c \
	pars/builting_cmd.c \
	pars/error_pipes.c \
	pars/error_quotes.c \
	pars/error_redirs_utils.c \
	pars/error_redirs.c \
	pars/error_syntax.c \
	pars/error_syntax2.c \
	pars/error_utils.c \
	pars/expand_utils.c \
	pars/free_cmd.c \
	pars/quoted_word.c \
	pars/tokens_utils.c \
	pars/tokens.c \
	pars/tokens1.c \
	pars/tokens2.c \
	pars/process_token.c \
	pars/tokens_get_word.c \
	exec/exec_check.c \
	exec/exec_check2.c \
	exec/exec_args.c \
	exec/exec_builtin.c \
	exec/exec_builtin2.c \
	exec/exec_builtin3.c \
	exec/exec_command.c \
	exec/exec_external_cmd.c \
	exec/exec_external_cmd2.c \
	exec/exec_external_cmd3.c \
	exec/exec_external_cmd4.c \
	exec/exec_pipe1.c \
	exec/exec_pipe2.c \
	exec/exec_pipe2,5.c \
	exec/exec_pipe3.c \
	exec/exec_pipe4.c \
	exec/exec_pipe5.c \
	exec/exec_child_builtin.c \
	exec/exec_pipe6.c \
	exec/exec_pipe7.c \
	exec/exec_pipe8.c \
	exec/exec_pipe9.c \
	exec/exec_redirection.c \
	exec/exec_redirection2.c \
	exec/exec_redirection3.c \
	exec/exec_redirection4.c \
	exec/exec_redirection5.c \
	exec/exec_utils.c \
	builtins/builtin_cd.c \
	builtins/builtin_echo.c \
	builtins/builtin_echo2.c \
	builtins/builtin_echo3.c \
	builtins/builtin_echo4.c \
	builtins/builtin_echo5.c \
	builtins/builtin_env.c \
	builtins/builtin_exit_exec.c \
	builtins/builtin_exit_exec2.c \
	builtins/builtin_exit.c \
	builtins/builtins_cd_pwd.c \
	builtins/builtin_export.c \
	builtins/builtin_export_utils.c \
	builtins/builtin_export_exec.c \
	builtins/builtin_export_exec2.c \
	builtins/shell_lvl.c \
	builtins/shell_lvl2.c \
	builtins/env_utils.c \
	builtins/env_utils2.c \
	builtins/env_utils3.c \
	pars/free_error.c \
	exec/exit_status.c \
	exec/exit_status2.c \
	exec/exit_utils.c \
	pars/signal_handeling.c \
	exec/heredoc_child.c \
	exec/heredoc_expansion.c \
	exec/heredoc_main.c \
	exec/heredoc_process.c \
	exec/heredoc_signal.c \
	exec/heredoc_utils.c \
	exec/pipes_child.c \
	exec/pipes_child2.c \
	exec/pipes_exec.c \
	exec/pipes_exec2.c \
	exec/pipes_exec3.c \
	exec/pipes_exec4.c \
	exec/pipes_exec5.c \
	exec/pipes_main.c \
	exec/pipes_parent.c \
	exec/pipes_setup.c \
	exec/find_exec.c \
	exec/find_exec2.c \
	pars/split_with_quotes.c

OBJ = $(SRC:.c=.o)
OBJ_DIR = obj
OBJF = $(addprefix $(OBJ_DIR)/, $(OBJ))

# === COMPILATION === #
CC = cc
CFLAGS = -Wall -Wextra -Werror
CPPFLAGS = -I. -Ilibft/includes -I/usr/include/readline
LDFLAGS = -Llibft -lft -lreadline

# === LIBFT === #
LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a

# === RULES === #
all: $(NAME)

$(NAME): $(OBJF) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJF) $(LDFLAGS) -o $(NAME)

$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

$(LIBFT):
	@make -C $(LIBFT_DIR)

clean:
	rm -rf $(OBJ_DIR)
	make -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(NAME)
	make -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re
