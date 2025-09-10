/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_external_cmd3.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 10:34:19 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/30 12:09:09 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	handle_fork_error2(char **args, char *exec_path, int redir_fds[3])
{
	int	i;

	perror("forks");
	free(exec_path);
	i = 0;
	while (args[i])
		free(args[i++]);
	free(args);
	close_parent_fds(redir_fds);
}

void	execute_forked_command(char **args, char *exec_path, int redir_fds[3],
		t_data *data)
{
	pid_t			pid;
	struct termios	term;
	struct termios	orig_term;
	void			*sig_handlers[2];
	int				i;

	setup_terminal_for_fork(&orig_term, &term, sig_handlers);
	pid = fork();
	data->child_pid = pid;
	if (pid == 0)
		execute_child_process(args, exec_path, redir_fds, data);
	else if (pid > 0)
		execute_parent_process(pid, redir_fds, &orig_term, sig_handlers);
	else
	{
		handle_fork_error2(args, exec_path, redir_fds);
		return ;
	}
	free(exec_path);
	i = 0;
	while (args[i])
		free(args[i++]);
	free(args);
}

void	execute_external_command(t_token *tokens, t_data *data)
{
	char					**args;
	char					*exec_path;
	t_external_cmd_params	params;

	params.tokens = tokens;
	params.data = data;
	params.args = &args;
	params.exec_path = &exec_path;
	params.redir_fds[0] = -1;
	params.redir_fds[1] = -1;
	params.redir_fds[2] = -1;
	if (!prepare_external_command(&params))
		return ;
	expand_args_variables(args, data->env);
	execute_forked_command(args, exec_path, params.redir_fds, data);
}

int	prepare_child_execution(t_token *tokens, t_data *data, char ***args,
		char **exec_path)
{
	int	redir_fds[3];

	if (!setup_redirections(tokens, redir_fds, data->env))
		return (0);
	if (!setup_external_args(tokens, args))
	{
		close_parent_fds(redir_fds);
		return (0);
	}
	*exec_path = find_executable((*args)[0], data->env);
	if (!*exec_path)
	{
		handle_command_not_found(*args, *exec_path, redir_fds);
		return (0);
	}
	return (1);
}

void	setup_terminal_for_fork(struct termios *orig_term, struct termios *term,
		void **sig_handlers)
{
	tcgetattr(STDIN_FILENO, orig_term);
	tcgetattr(STDIN_FILENO, term);
	term->c_lflag &= ~(1 << 9);
	tcsetattr(STDIN_FILENO, TCSANOW, term);
	sig_handlers[0] = signal(SIGINT, SIG_IGN);
	sig_handlers[1] = signal(SIGQUIT, SIG_IGN);
}
