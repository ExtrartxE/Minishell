/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_builtin.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 10:32:14 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/30 13:12:13 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	setup_redirections_for_builtin(t_token *tokens, int *redir_fds, char **env)
{
	if (!setup_redirections(tokens, redir_fds, env))
		return (0);
	redirect_fds(redir_fds[0], redir_fds[1], redir_fds[2]);
	return (1);
}

void	setup_command_fds(t_token *tokens, int *saved_fds, int *redir_fds,
		char **env)
{
	saved_fds[0] = dup(STDIN_FILENO);
	saved_fds[1] = dup(STDOUT_FILENO);
	if (!setup_redirections_for_builtin(tokens, redir_fds, env))
	{
		dup2(saved_fds[0], STDIN_FILENO);
		dup2(saved_fds[1], STDOUT_FILENO);
		close(saved_fds[0]);
		close(saved_fds[1]);
		return ;
	}
}

void	close_command_fds(int *redir_fds, int *saved_fds)
{
	if (redir_fds[0] != -1)
		close(redir_fds[0]);
	if (redir_fds[1] != -1)
		close(redir_fds[1]);
	if (redir_fds[2] != -1)
		close(redir_fds[2]);
	dup2(saved_fds[0], STDIN_FILENO);
	dup2(saved_fds[1], STDOUT_FILENO);
	close(saved_fds[0]);
	close(saved_fds[1]);
}

int	check_in_pipeline(t_token *tokens)
{
	t_token	*curr;
	int		in_pipeline;

	in_pipeline = 0;
	curr = tokens;
	while (curr)
	{
		if (curr->type == PIPE)
		{
			in_pipeline = 1;
			break ;
		}
		curr = curr->next;
	}
	return (in_pipeline);
}

void	execute_pwd_export_unset(char **args, t_data *data)
{
	char	*clean_cmd;

	if (!args || !args[0])
		return ;
	clean_cmd = remove_quotes_from_arg(args[0]);
	if (!clean_cmd)
		clean_cmd = ft_strdup(args[0]);
	if (!clean_cmd)
		return ;
	if (ft_strncmp(clean_cmd, "pwd", 3) == 0 && ft_strlen(clean_cmd) == 3)
		builtin_pwd();
	else if (ft_strncmp(clean_cmd, "export", 6) == 0
		&& ft_strlen(clean_cmd) == 6)
		builtin_export(args, data);
	else if (ft_strncmp(clean_cmd, "unset", 5) == 0
		&& ft_strlen(clean_cmd) == 5)
		builtin_unset(args, data);
	free(clean_cmd);
}
