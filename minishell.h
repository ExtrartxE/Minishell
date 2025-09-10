/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/17 10:31:25 by ncapellu          #+#    #+#             */
/*   Updated: 2025/05/01 11:35:40 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "libft/includes/ft_printf.h"
# include "libft/includes/libft.h"
# include <fcntl.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/wait.h>
# include <termios.h>
# include <unistd.h>

extern int				g_exit_status;

# define INPUT 1 // "<"
# define HEREDOC 2 // "<<"
# define TRUNC 3 // ">"
# define JOIN 4 // ">>"
# define PIPE 5 // "|"
# define CMD 6 // "cmd"
# define ARG 7 // "-arg"

/* Définitions manquantes pour les pipes */
# define MAX_PIPES 100

/* Structures pour les commandes et tokens */
typedef struct s_redir
{
	char				*file;
	int					type;
	struct s_redir		*next;
}						t_redir;

typedef struct s_cmd
{
	char				**args;
	t_redir				*redirs;
	int					pipe_in;
	int					pipe_out;
	struct s_cmd		*next;
}						t_cmd;

typedef struct s_token
{
	char				*value;
	int					type;
	struct s_token		*next;
}						t_token;

/* Structure de données principale */
typedef struct s_data
{
	pid_t				child_pid;
	char				**env;
	t_token				*tokens;
	t_cmd				*commands;

	/* Ajouts pour les pipes */
	int					argc;
	char				**argv;
	char				**cmds[MAX_PIPES];
	char				*path;
	char				**paths;
	int					cmd_count;
	int					pipes[MAX_PIPES][2];
	int					infile;
	int					outfile;
}						t_data;

typedef struct s_delim
{
	char				**delimiters;
	int					num_delimiters;
}						t_delim;

typedef struct s_CommandBlock
{
	char				**command;
	char				*input_file;
	char				*output_file;
	int					append_mode;
	char				*heredoc_delimiter;
}						t_CommandBlock;

typedef struct s_child_ctx
{
	struct termios		child_term;
	char				**command;
}						t_child_ctx;

typedef struct s_pipe_ctx
{
	t_CommandBlock		*blocks;
	int					i;
	int					block_count;
	int					pipefd[2][2];
	int					in_fd;
	t_data				*data;
	pid_t				*pids;
	int					*heredoc_fds;
}						t_pipe_ctx;

typedef struct s_pipe_params
{
	int					block_count;
	int					pipefd[2][2];
	int					*in_fd;
	t_data				*data;
	pid_t				*pids;
	int					*heredoc_fds;
}						t_pipe_params;

typedef struct s_exec_ctx
{
	t_CommandBlock		*blocks;
	int					i;
	int					block_count;
	int					heredoc_fd;
	int					in_fd;
	char				*input_file;
	char				*output_file;
	int					append_mode;
}						t_exec_ctx;

typedef struct s_io_params
{
	int					heredoc_fd;
	char				*input_file;
	char				*output_file;
	int					append_mode;
}						t_io_params;

typedef struct s_pipe_config
{
	t_data				*data;
	int					cmd_index;
	char				**cmd;
	int					num_pipes;
}						t_pipe_config;

typedef struct s_parent_context
{
	t_data				*data;
	int					*pids;
	int					status;
}						t_parent_context;

typedef struct s_pipe_init_context
{
	pid_t				*pids;
	int					*heredoc_fds;
	int					block_count;
	void				(**old_sigint)(int);
	void				(**old_sigquit)(int);
}						t_pipe_init_context;

typedef struct s_cleanup_context
{
	char				*exec_path;
	int					in_fd;
	int					(*pipefd)[2];
	int					current_index;
	int					block_count;
}						t_cleanup_context;

typedef struct s_process_params
{
	t_CommandBlock		*blocks;
	int					block_index;
	int					block_count;
	int					(*pipefd)[2][2];
	int					in_fd;
	t_data				*data;
	int					*heredoc_fds;
}						t_process_params;

typedef struct s_quote_params
{
	int					in_quotes;
	int					quote_type;
	int					i;
	int					j;
}						t_quote_params;

typedef struct s_heredoc_info
{
	int					fd[2];
	char				*delimiter;
	int					expand_vars;
}						t_heredoc_info;

typedef struct s_pipeline_context
{
	t_CommandBlock		*blocks;
	int					block_count;
	t_data				*data;
	pid_t				*pids;
	int					pipefd[2][2];
	int					heredoc_fds[200];
	void				*old_handlers[2];
}						t_pipeline_context;

typedef struct s_pipe_init_context2
{
	pid_t				*pids;
	int					*heredoc_fds;
	int					block_count;
	void				(**old_sigint)(int);
	void				(**old_sigquit)(int);
}						t_pipe_init_context2;

typedef struct s_stdout_params
{
	char				*output_file;
	int					append_mode;
	int					block_count;
	int					(*pipefd)[2][2];
}						t_stdout_params;

typedef struct s_external_cmd_params
{
	t_token				*tokens;
	t_data				*data;
	char				***args;
	char				**exec_path;
	int					redir_fds[3];
}						t_external_cmd_params;

typedef struct s_child_output_params
{
	char				*output_file;
	int					append_mode;
	int					block_count;
	int					(*pipefd)[2];
}						t_child_output_params;

typedef struct s_pipe_init_params
{
	pid_t				*pids;
	int					*heredoc_fds;
	int					block_count;
	void				(**old_sigint)(int);
	void				(**old_sigquit)(int);
}						t_pipe_init_params;

typedef struct s_heredoc_params
{
	int					fd[2];
	char				*delimiter;
	int					is_last_heredoc;
	char				**env;
	int					expand_vars;
}						t_heredoc_params;

typedef struct s_expansion_context
{
	char				*line;
	char				*result;
	char				**env;
	int					j;
	int					i;
	int					in_quotes;
	char				quote_type;
}						t_expansion_context;

/* Nouvelles structures pour exec_pipe4.c */
typedef struct s_child_io_ctx
{
	int					heredoc_fd;
	char				*input_file;
	int					in_fd;
	int					i;
}						t_child_io_ctx;

typedef struct s_child_out_ctx
{
	char				*output_file;
	int					append_mode;
	int					pipefd[2][2];
	int					i;
	int					block_count;
}						t_child_out_ctx;

typedef struct s_child_close_ctx
{
	int					*heredoc_fds;
	int					block_count;
	int					in_fd;
	int					pipefd[2][2];
	int					i;
}						t_child_close_ctx;

typedef struct s_cmd_exec_ctx
{
	t_CommandBlock		*blocks;
	int					i;
	int					block_count;
	int					pipefd[2][2];
	int					*in_fd;
	t_data				*data;
	pid_t				*pids;
	int					*heredoc_fds;
}						t_cmd_exec_ctx;

typedef struct s_child_setup_ctx
{
	t_CommandBlock		*block;
	int					block_index;
	t_data				*data;
	int					*is_builtin_cmd;
	char				**exec_path;
}						t_child_setup_ctx;

typedef struct s_child_cmd_ctx
{
	t_CommandBlock		*block;
	t_data				*data;
	char				*exec_path;
	int					is_builtin_cmd;
}						t_child_cmd_ctx;

/* Nouvelles structures pour redirection */
typedef struct s_err_check
{
	int					*has_error;
	char				**error_filename;
}						t_err_check;

typedef struct s_redir_setup
{
	t_token				*tokens;
	t_token				*last_input;
	t_token				*last_output;
	int					*input_fd;
	int					*output_fd;
	int					*heredoc_fd;
}						t_redir_setup;

typedef struct s_io_setup
{
	int					*input_fd;
	int					*output_fd;
	int					*heredoc_fd;
}						t_io_setup;

typedef struct s_err_setup
{
	int					*has_error;
	char				**error_filename;
	char				**env;
}						t_err_setup;

typedef struct s_hd_setup
{
	t_token				*last_input;
	int					has_error;
	int					*heredoc_fd;
	char				**env;
}						t_hd_setup;

typedef struct s_input_files
{
	int					*output_fd;
	int					*heredoc_fd;
	char				**error_filename;
}						t_input_files;

typedef struct s_output_files
{
	int					*heredoc_fd;
	char				**error_filename;
}						t_output_files;

typedef struct s_pipeline_config
{
	t_CommandBlock		*blocks;
	int					block_count;
	t_data				*data;
	pid_t				*pids;
	int					*heredoc_fds;
}						t_pipeline_config;

typedef struct s_input_file_ctx
{
	int					*input_fd;
	int					*output_fd;
	int					*heredoc_fd;
	char				**error_filename;
}						t_input_file_ctx;

typedef struct s_redir_ctx
{
	int					*input_fd;
	int					*output_fd;
	int					*heredoc_fd;
	char				**env;
}						t_redir_ctx;

typedef struct s_exec_context_params
{
	t_CommandBlock		*blocks;
	int					i;
	int					block_count;
	int					pipefd[2][2];
	int					*in_fd;
	t_data				*data;
	pid_t				*pids;
	int					*heredoc_fds;
}						t_exec_context_params;

typedef struct s_token_state
{
	t_token				**head;
	t_token				**current;
	int					*i;
	int					*heredoc_next;
}						t_token_state;

typedef struct s_init_state
{
	int					*i;
	int					*heredoc_next;
	t_token				**current;
}						t_init_state;

typedef struct s_pipe_index_info
{
	int					pipefd[2][2];
	int					*in_fd;
	int					index;
}						t_pipe_index_info;

typedef struct s_io_fds
{
	int					*input_fd;
	int					*output_fd;
}						t_io_fds;

typedef struct s_input_config
{
	int					*output_fd;
	int					*heredoc_fd;
	char				**error_filename;
}						t_input_config;

typedef struct s_heredoc_config
{
	t_token				*last_input;
	int					has_error;
	char				**env;
	char				**error_filename;
}						t_heredoc_config;

typedef struct s_heredoc_setup
{
	char				*delimiter;
	int					is_last_heredoc;
	char				**env;
	int					expand_vars;
}						t_heredoc_setup;

typedef struct s_heredoc_state
{
	t_heredoc_setup		setup;
	t_heredoc_params	params;
	struct termios		orig_term;
	void				(*old_sigint)(int);
	void				(*old_sigquit)(int);
	char				*delimiter;
	int					fd[2];
	pid_t				pid;
	int					status;
}						t_heredoc_state;

typedef struct s_quote_ctx
{
	int					i;
	int					j;
	int					in_quotes;
	char				quote_char;
}						t_quote_ctx;

/* builtins_echo.c */
void					handle_exit_status_echo(char **ptr);
void					process_variable_echo(char *ptr, t_data *data);
void					handle_quotes_echo(char **ptr, int *in_quotes,
							char *quote_type);
void					echo_print_char(char **ptr, int in_quotes,
							int *next_exists);
void					handle_flag_echo(char **ptr, int *no_newline);

/* builtins_echo3.c */
void					handle_flag_echo(char **ptr, int *no_newline);
void					handle_no_variable(char **ptr);
void					handle_exit_status_echo(char **ptr);
void					print_variable_value(char *var_name, t_data *data,
							int len);
void					process_variable_echo(char *ptr, t_data *data);

/* builtins_echo4.c */
void					handle_dollar_cases(char **ptr, t_data *data,
							char quote_type, int in_quotes);
void					get_var_name_echo(char *dst, char *src);
void					handle_env_var_echo(char **ptr, t_data *data);
void					handle_dollar_echo(char **ptr, t_data *data,
							char quote_type, int in_quotes);
void					skip_spaces(char **ptr);

/* builtins_echo.5c */
void					process_in_quotes(char **ptr);
void					skip_spaces_outside_quotes(char **ptr,
							int *next_exists);
void					process_char_echo(char **ptr, int *in_quotes,
							char *quote_type, int *next_exists);
void					skip_command_echo(char **ptr);
void					handle_char_echo(char **ptr, t_data *data,
							int *in_quotes, char *quote_type);

/* builtins_echo_main.c */
void					handle_dollar_echo(char **ptr, t_data *data,
							char quote_type, int in_quotes);
void					process_char_echo(char **ptr, int *in_quotes,
							char *quote_type, int *next_exists);
void					skip_command_echo(char **ptr);
void					execute_echo_loop(char *ptr, t_data *data,
							int no_newline);
void					execute_echo(char *command, t_data *data);

/* builtins_env.c */
void					print_all_env(char **env);
void					find_env_vars(char **args, char **env, int i);
void					execute_env(char **args, char **env);

/* builtins_exit.c */
int						check_is_numeric(char *arg);
void					handle_exit_non_numeric(char *arg);
void					handle_exit_arg_numeric(char *arg, int *exit_status);
int						count_args(char **args);
void					print_too_many_args(void);

/* builtins_exit2.c */
int						process_exit_args(char **args, int *exit_status);
int						handle_multiple_args_exit(char **args);
char					*get_clean_arg(char *arg);

/* builtins_exit_main.c */
void					exit_in_pipe(char **args);
void					exit_not_in_pipe_numeric_arg(char **args,
							int *real_exit_status);
void					exit_not_in_pipe(char **args);
void					execute_exit(char **args, int in_pipe);

/* builtins_cd.c */
void					update_pwd_vars(t_data *data, char *current_dir,
							char *new_dir);
void					cd_to_dir(t_data *data, char *target_dir,
							char current_dir[1024]);
void					cd_to_home(t_data *data, char current_dir[1024]);
void					get_oldpwd(t_data *data, char **target_dir, int *valid);
void					cd_to_oldpwd(t_data *data, char current_dir[1024]);

/* builtins_cd_pwd.c */
void					execute_cd(char **args, t_data *data);
void					builtin_pwd(void);

/* builtin_export.c */
void					export_no_args(t_data *data);
void					copy_env_to_sorted(char **env, char **sorted_env,
							int env_size);
void					sort_env_array(char **sorted_env, int env_size);
int						compare_env_names(char *var1, char *var2);
void					print_exported_vars(char **sorted_env, int env_size);

/* builtin_export_utils.c */
void					free_sorted_env(char **sorted_env, int env_size);
int						is_valid_identifier(char *key);
void					print_invalid_identifier(char *key);
char					*find_key_end(char *key);
int						check_append_mode(char *key_end);

/* builtin_export_exec.c */
char					*create_new_appended_value(char *current_value,
							char *value);
void					handle_existing_value(t_data *data, char *key,
							char *current_value, char *value);
void					process_append_value(t_data *data, char *key,
							char *value);
void					handle_export_append(t_data *data, char *key,
							char *key_end, char tmp);
void					handle_export_equals(t_data *data, char *key,
							char *key_end, char tmp);

/* builtin_export_exec2.c */
void					process_arg_for_export(t_data *data, char *arg);
void					builtin_export(char **args, t_data *data);
void					builtin_unset(char **args, t_data *data);

/* shell_lvl.c */
int						check_in_minishell(char **env);
int						get_shlvl_value(char **env);
void					update_shlvl(t_data *data, int shlvl);
void					add_env_var(t_data *data, char *var_str);

/* shell_lvl2.c */
void					add_shlvl_if_missing(t_data *data, int shlvl);
void					add_minishell_var(t_data *data);
void					handle_shell_level(t_data *data);

/* env_utils.c */
int						count_env_variables(char **env);
char					**duplicate_env(char **env);
void					free_env_partial(char **env, int index);
int						check_env_name_match(char *env_var, char *name,
							size_t name_len);
int						find_env_var(char **env, char *name);

/* env_utils2.c */
char					*prepare_env_var(char *name, char *value);
void					replace_env_var(t_data *data, char *new_var, int index);
int						create_new_env(t_data *data, char *new_var);
void					set_env_var(t_data *data, char *name, char *value);
char					*prepare_env_var_equals(char *name, char *value,
							int has_equals);

/* env_utils3.c */
void					set_env_var_with_equals(t_data *data, char *name,
							char *value, int has_equals);
char					**allocate_new_env(int env_size);
void					copy_env_except_index(char **src, char **dest,
							int index, int env_size);
void					unset_env_var(t_data *data, char *name);
void					copy_updated_env(char **src, char **dest, int size);

/* find_exec.c */
char					*get_path_from_env(char **env);
char					*build_cmd_path(char *token, char *cmd);
char					*try_path_token(char *token, char *cmd, char *path_env);
char					*find_executable(char *cmd, char **env);

/* find_exec2.c */
char					*get_token_start(char **str);
void					find_token_end(char *start, char **end,
							const char *delim);
void					update_str_pointer(char **str, char *end);
char					*ft_strtok(char **str, const char *delim);

/* exec_check.c */
int						is_builtin(const char *cmd);
int						has_pipe(t_token *tokens);
void					check_token_is_cmd(t_token *tokens, int *has_cmd);
void					find_heredoc_tokens(t_token *tokens, t_token **last_hd);
int						check_token_is_redirection(t_token *token);

/* exec_command.c */
void					handle_simple_redirection(t_token *redir, t_data *data);
void					handle_file_redirection(t_token *redir);
void					process_redirections_only(t_data *data);
void					execute_command_by_type(t_data *data, int has_cmd);
void					execute_command(char *command, t_data *data);

/* exec_redirection.c */
void					find_redirection_tokens(t_token *tokens,
							t_token **last_input, t_token **last_output);
int						process_input_files(t_token *tokens,
							t_err_check *err_check);
int						setup_redirection_files(t_token *tokens, t_io_setup *io,
							t_err_setup *errs);

/* exec_redirection2.c */
int						cleanup_redir_err(char **error_filename, int *output_fd,
							int *heredoc_fd);
int						handle_input_error(int *output_fd, int *heredoc_fd,
							char **error_filename);
int						setup_input_file2(t_token *last_input, int *input_fd,
							t_input_config *config);
int						setup_redirections(t_token *tokens, int *redir_fds,
							char **env);

/* exec_redirection3.c */
int						setup_heredoc_fd(t_token *current,
							t_hd_setup *hd_setup);
int						initialize_redirection(t_token *tokens, t_io_setup *io,
							t_err_setup *errs, t_redir_setup *setup);
int						process_heredocs2(t_token *tokens, int *heredoc_fd,
							t_heredoc_config *config);
int						setup_output_file2(t_token *last_output, int *output_fd,
							int *heredoc_fd, char **error_filename);
void					redirect_fds(int input_fd, int output_fd,
							int heredoc_fd);

/* exec_args.c */
int						check_is_redirection_target(t_token *tokens,
							t_token *current);
int						count_command_args(t_token *tokens);
void					collect_command_args(t_token *tokens, char **args,
							int arg_count);
char					**build_command_args(t_token *tokens);
char					*build_echo_command(char **args);

/* exec_builtin.c */
int						setup_redirections_for_builtin(t_token *tokens,
							int *redir_fds, char **env);
void					setup_command_fds(t_token *tokens, int *saved_fds,
							int *redir_fds, char **env);
void					close_command_fds(int *redir_fds, int *saved_fds);
int						check_in_pipeline(t_token *tokens);
void					execute_pwd_export_unset(char **args, t_data *data);

/* exec_builtin2.c */
void					execute_echo2(char **args, t_data *data);
void					execute_exit2(char **args, t_token *tokens);
void					execute_builtin_command(char **args, t_data *data,
							t_token *tokens);
void					execute_builtin(t_token *tokens, t_data *data);
void					free_and_set_env(t_data *data, char *key,
							char *new_value);
char					*expand_value_if_needed(char *value, t_data *data);

/* exec_external_cmd.c */
void					collect_command_args_dup(t_token *tokens, char **args,
							int arg_count);
char					**build_external_args(t_token *tokens);
void					remove_quotes_from_args(char **args);
int						setup_external_args(t_token *tokens, char ***args);
void					handle_command_not_found(char **args, char *exec_path,
							int *redir_fds);
void					expand_args_variables(char **args, char **env);

/* exec_external_cmd2.c */
void					prepare_child_process(int redir_fds[3]);
void					execute_child_process(char **args, char *exec_path,
							int redir_fds[3], t_data *data);
void					handle_child_exit(int status);
void					close_parent_fds(int redir_fds[3]);
void					execute_parent_process(pid_t pid, int redir_fds[3],
							struct termios *orig_term, void *sig_handlers[2]);

/* exec_external_cmd3.c */
void					setup_terminal_for_fork(struct termios *orig_term,
							struct termios *term, void **sig_handlers);
int						prepare_external_command(t_external_cmd_params *params);
void					execute_forked_command(char **args, char *exec_path,
							int redir_fds[3], t_data *data);
void					execute_external_command(t_token *tokens, t_data *data);
int						prepare_child_execution(t_token *tokens, t_data *data,
							char ***args, char **exec_path);

/* exec_utils.c */
void					free_str_array(char **array);
int						setup_command_blocks(t_token *tokens,
							t_CommandBlock **blocks, int *block_count);
t_token					*find_block_boundaries(t_token *current,
							t_token **block_end);
int						count_command_block_args(t_token *block_start,
							t_token *block_end);
void					cleanup_command_blocks(t_CommandBlock *blocks, int j);

/* exec_pipe1.c */
void					allocate_block_command(t_CommandBlock *blocks, int i,
							int cmd_arg_count);
void					extract_command_args(t_token *block_start,
							t_token *block_end, t_CommandBlock *block, int i);
void					extract_redirection_info(t_token *block_start,
							t_token *block_end, t_CommandBlock *block, int i);
void					extract_output_redirect(t_token *block_start,
							t_token *block_end, t_CommandBlock *block, int i);
void					extract_append_redirect(t_token *block_start,
							t_token *block_end, t_CommandBlock *block, int i);
void					prepare_child_environment(t_pipe_ctx *ctx,
							t_child_ctx *child_ctx);

/* exec_pipe2.c */
void					extract_heredoc_delim(t_token *block_start,
							t_token *block_end, t_CommandBlock *block, int i);
void					process_command_block(t_token *block_start,
							t_token *block_end, t_CommandBlock *blocks, int i);
void					free_command_blocks(t_CommandBlock *blocks,
							int block_count);
void					find_blocks_and_process(t_token *tokens,
							t_CommandBlock *blocks, int block_count);
void					tokens_to_pipeline(t_token *tokens, t_data *data);
int						is_builtin_command(t_CommandBlock *block);

/* exec_pipe3.c */
int						tmp_fd_valid(int tmp_fd);
void					init_basic_execution(pid_t *pids, int *heredoc_fds,
							int block_count);
void					init_pipe_execution(t_pipe_init_params *params);
int						setup_single_heredoc(t_CommandBlock *block,
							int *heredoc_fds, int index, char **env);
int						cleanup_on_heredoc_error(int *heredoc_fds, int index);
int						setup_heredocs(t_CommandBlock *blocks, int block_count,
							int *heredoc_fds, char **env);
int						setup_pipe_fds(int pipefd[2][2], int i,
							int block_count);
int						setup_builtin_args(t_CommandBlock *block, int i,
							char **env, int *is_builtin_cmd);

/* exec_pipe4.c */
void					setup_child_stdin(t_child_io_ctx *ctx);
void					setup_child_stdout(t_child_out_ctx *ctx);
void					cleanup_heredocs(int *heredoc_fds, int block_count);
void					handle_command_execution(t_cmd_exec_ctx *ctx);
void					execute_pipeline_command(t_cmd_exec_ctx *ctx);
void					setup_child_process(t_child_setup_ctx *ctx);
void					execute_child_command(t_child_cmd_ctx *ctx);
void					create_child_process(t_cmd_exec_ctx *ctx, pid_t *pid);
void					setup_child_io(t_pipe_ctx *ctx);
void					setup_child_output(t_child_out_ctx *ctx);
void					close_all_pipe_fds(t_pipe_ctx *ctx);
void					setup_child_io2(t_cmd_exec_ctx *ctx);
void					close_child_handles(t_cmd_exec_ctx *ctx);
void					execute_cmd(t_CommandBlock *block, t_data *data,
							char *exec_path, int is_builtin_cmd);
int						close_heredocs_on_fail(int i, int *heredoc_fds);

/* exec_pipe5.c */
void					execute_child_builtin(char **command, t_data *data,
							int in_pipe);
void					setup_pipeline_child(struct termios *child_term,
							char **command);
void					wait_for_children(pid_t *pids, int block_count,
							int *last_exit_status);
void					restore_signal_handlers(void (*old_sigint)(int),
							void (*old_sigquit)(int), int last_exit_status);
void					prepare_pipeline_child(struct termios *child_term,
							char **command, char **env);

/* exec_pipe6.c */
int						execute_pipeline_blocks(t_CommandBlock *blocks,
							int block_count, t_data *data, pid_t *pids);
int						execute_pipeline(t_CommandBlock *blocks,
							int block_count, t_data *data);
// exec_pipes7.c
void					init_pipe_arrays(int pipefd[2][2], int *heredoc_fds,
							int max_blocks);
int						prepare_pipeline(t_CommandBlock *blocks,
							int block_count, int *heredoc_fds, char **env);
int						prepare_pipeline_execution(t_pipeline_config *config,
							int pipefd[2][2], int *in_fd);
void					setup_execution_context(t_cmd_exec_ctx *ctx,
							t_exec_context_params *params);
void					close_child_fds(t_child_close_ctx *ctx);

/* free_error.c */
void					ft_free_split(char **tab);
char					**free_tab(char **tab, int word_index);
void					handle_sigquit(int sig);

/* signal_handeling.c */
void					handle_sigint(int sig);
void					setup_terminal(void);
void					setup_parent_signals(void);
void					setup_child_signals(void);
void					setup_signal_handlers(void);

/* heredoc_signal.c */
void					heredoc_sigint_handler(int sig);
void					setup_heredoc_signals(void (**old_sigint)(int),
							void (**old_sigquit)(int));
void					restore_heredoc_signals(void (*old_sigint)(int),
							void (*old_sigquit)(int));
void					child_heredoc_signal_setup(void);
void					handle_heredoc_termios(struct termios *orig_term,
							struct termios *term);

/* heredoc_process.c */
char					*process_heredoc_delimiter(char *delimiter,
							int *expand_vars);
int						create_heredoc_pipe(int fd[2]);
void					close_heredoc_pipe(int fd[2], int keep_read);
int						process_heredoc_status(int status, int fd[2]);
void					cleanup_heredoc_resources(char *delimiter);

/* heredoc_expansion.c */
char					*special_heredoc_expansion(char *line, char **env);
void					process_exit_status_2(char *result, int *j);
void					process_env_var_2(char *result, int *j, char *var_name,
							char **env);
void					process_exit_status(const char *input, char *result,
							const char *exit_str, size_t *j);
/* heredoc_child.c */
void					handle_heredoc_child(t_heredoc_params *params);

/* heredoc_main.c */
int						handle_heredocs(t_delim delim, char **env,
							int is_last_heredoc);
int						setup_heredocs_sequentially(t_CommandBlock *blocks,
							int block_count, int *heredoc_fds, char **env);
int						handle_heredoc_fork_error(char *delimiter, int fd[2],
							void (*old_sigint)(int), void (*old_sigquit)(int));
int						handle_heredoc_parent(pid_t pid, int fd[2],
							int *status);
int						validate_heredoc_args(t_delim delim);

/* exit_status.c */
char					*replace_exit_status(const char *input);

// exit_util.c
int						get_end_index(const char *str, int i);
char					*handle_env_var_expansion(const char *input, char **env,
							int i);
int						is_in_quotes(const char *str, const char *pos);

/* exit_status2.c */
char					*expand_env_variables(const char *input, char **env);

// pipes_child2.c
void					handle_quote_char(char *arg, char *processed,
							t_quote_params *params);
char					*prepare_quote_processing(char *arg);

/* pipes_child.c */
void					pipes_child_setup_stdin(int heredoc_fd,
							char *input_file, int in_fd, int i);
void					pipes_child_setup_stdout(t_stdout_params *params,
							int i);
void					pipes_child_close_fds(int *heredoc_fds, int block_count,
							int in_fd, int pipefd[2][2]);
void					pipes_child_execute_builtin(char **command,
							t_data *data, int in_pipe);
void					pipes_child_setup_process(struct termios *child_term,
							char **command);

/* pipes_exec.c (suite) */
void					validate_command(t_pipe_ctx *ctx, int *valid_cmd);
pid_t					fork_child_process(t_pipe_ctx *ctx);
void					manage_cmd_pipe_fds(t_pipe_ctx *ctx);
void					create_pipe_child_process(t_pipe_ctx *ctx);
void					setup_pipe_context(t_pipe_ctx *ctx,
							t_CommandBlock *blocks, int i,
							t_pipe_params *params);
void					process_pipeline_command(t_CommandBlock *blocks, int i,
							t_pipe_params *params);
int						setup_pipeline_signals(int *heredoc_fds,
							int block_count, void **old_handlers);
void					init_pipe_fds(int pipefd[2][2]);
void					process_pipeline(t_CommandBlock *blocks,
							int block_count, t_data *data, pid_t *pids);
int						pipes_execute_pipeline(t_CommandBlock *blocks,
							int block_count, t_data *data);
void					configure_child_process(t_child_ctx *ctx);

/* pipes_main.c */
char					*process_quoted_arg(char *arg);
void					handle_pipeline(char *input, t_data *data);
char					**dup_cmd_args(char **cmd_args);
int						pipes_setup_pipe_fds(int pipefd[2][2], int i,
							int block_count);

/* pipes_parent.c */
void					handle_fork_error(int *heredoc_fds, int block_count,
							int pipefd[2][2], char *exec_path);
void					cleanup_parent_resources(t_cleanup_context *ctx);
void					handle_child_exit_status(int status,
							int *last_exit_status, int *is_signaled,
							int *signal_type);
void					pipes_wait_children(pid_t *pids, int block_count,
							int *last_exit_status);
void					pipes_restore_signal_handlers(void (*old_sigint)(int),
							void (*old_sigquit)(int), int last_exit_status);

/* pipes_setup.c */
void					process_heredoc_setup(int block_count,
							int *heredoc_fds);
int						pipes_setup_heredocs(t_CommandBlock *blocks,
							int block_count, int *heredoc_fds, char **env);
int						setup_builtin_args2(t_CommandBlock *block, char **env,
							int *is_builtin_cmd);
void					pipes_cleanup_heredocs(int *heredoc_fds,
							int block_count);
void					pipes_init_pipe_execution(t_pipe_init_context2 *ctx);

/* split_with_quotes.c */
char					**ft_split_with_quotes(char const *s, char c);

/* PARSING */

/* builting_cmd.c */
t_cmd					*build_command_list(t_token *tokens);
char					*remove_quotes_from_arg(const char *str);

// builting_utils.c
char					*remove_quotes_from_arg(const char *str);
char					**realloc_args(char **args, int size);
int						add_argument_to_cmd(t_cmd *cmd, char *clean_value);
int						ft_isspace(char c);
void					add_redirection(t_cmd *cmd, t_token *token,
							t_token *next);

// error_pipes.c
int						check_pipes_and_point_comma(const char *line);

// error_quotes.c
int						check_quotes(const char *line);
int						check_unclosed_quotes(const char *line);

// error_redirs_utils.c
int						is_redirection_char(char c);
int						check_heredoc_syntax(const char *line, int *i);
int						check_valid_redir(const char *line, int i);
int						check_redir_token(const char *line, int j);
int						check_invalid_token(const char *line, int i);

// error_redirs.c
int						check_redirections(const char *line);
int						check_consecutive_redirs(const char *line);

// error_syntax.c
int						check_redir_syntax(const char *line, int *i);
int						check_syntax(const char *line);

// error_syntax2.c
int						print_syntax_error(const char *token);
int						check_redir_newline_error(const char *line, int i);
int						print_redir_error(const char *line);
int						print_pipe_error(const char *line);

// error_utils.c
int						is_space(char c);
const char				*get_unexpected_token(const char *line, int i);
int						check_pipe_syntax(const char *line, int *i);

// expand_utils.c
char					*replace_substr(const char *src, int start, int end,
							const char *replacement);
char					*get_env_value(char *var, char **env);

// free_cmd.c
void					free_commands(t_cmd **cmds);
void					free_tokens(t_token **tokens);

// quote.c
int						is_quote(char c);
int						remove_quotes(char **str);

// quoted_word.c
char					*get_quoted_word(const char *line, int *i, char quote);
char					*get_word(const char *line, int *i);

// tokens_utils.c
t_token					*create_token(const char *value, int type);
int						join_token(t_token **head, t_token **current,
							const char *value, int type);
int						is_operator(const char *str);
void					skip_whitespace(const char *str, int *i);
int						should_skip_char(char c, int in_quotes,
							char quote_type);

// tokens.c
void					init_token_state(t_token_state *s, t_token **head,
							t_init_state *init);
int						tokenize_loop(const char *line, t_token **head,
							char **env);
int						handle_quotes(char **str);
int						expand_home(t_token *token);
t_token					*tokenize(const char *line, char **env);

// tokens1.c
void					handle_quotes_loop(const char *line, int *i,
							int *in_quotes, char *quote_type);
int						word_len_loop(const char *line, int *i, int *len);
int						calculate_word_length(const char *line, int start,
							int *end);
void					copy_word_loop(const char *line, int start, int end,
							char *result);
char					*get_word_value(const char *line, int *i);

// tokens2.c
int						determine_token_type(t_token_state *s);
char					*get_operator_value(const char *line, int *i,
							int op_type);
int						create_and_add_token(t_token_state *s, char *val,
							int type);
int						handle_token_state(const char *line, t_token_state *s);
int						is_in_single_quotes(const char *str);

// process_token.c
int						process_heredoc(t_token_state *s);
int						process_heredoc_arg(const char *line, t_token_state *s);
int						process_operator(const char *line, t_token_state *s);
int						process_word(const char *line, t_token_state *s);

#endif