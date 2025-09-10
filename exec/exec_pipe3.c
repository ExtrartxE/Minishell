/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe3.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 10:38:43 by ncapellu          #+#    #+#             */
/*   Updated: 2025/05/01 11:39:50 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	setup_single_heredoc(t_CommandBlock *block, int *heredoc_fds, int index,
		char **env)
{
	t_delim	delim;
	int		result;

	delim.num_delimiters = 1;
	delim.delimiters = malloc(sizeof(char *));
	if (!delim.delimiters)
		return (0);
	delim.delimiters[0] = ft_strdup(block->heredoc_delimiter);
	heredoc_fds[index] = handle_heredocs(delim, env, 1);
	result = (heredoc_fds[index] >= 0);
	free(delim.delimiters[0]);
	free(delim.delimiters);
	return (result);
}

int	cleanup_on_heredoc_error(int *heredoc_fds, int index)
{
	int	j;

	perror("Heredoc failed");
	j = 0;
	while (j < index)
	{
		if (heredoc_fds[j] >= 0)
			close(heredoc_fds[j]);
		j++;
	}
	return (0);
}

int	setup_heredocs(t_CommandBlock *blocks, int block_count, int *heredoc_fds,
		char **env)
{
	int	i;

	i = 0;
	while (i < block_count)
	{
		if (blocks[i].heredoc_delimiter)
		{
			if (!setup_single_heredoc(&blocks[i], heredoc_fds, i, env))
				return (cleanup_on_heredoc_error(heredoc_fds, i));
		}
		i++;
	}
	return (1);
}

int	setup_pipe_fds(int pipefd[2][2], int i, int block_count)
{
	if (i < block_count - 1)
	{
		if (pipe(pipefd[i % 2]) < 0)
		{
			perror("Pipe creation failed");
			return (0);
		}
	}
	return (1);
}

int	setup_builtin_args(t_CommandBlock *block, int i, char **env,
		int *is_builtin_cmd)
{
	char	*exec_path;

	exec_path = NULL;
	(void)i;
	*is_builtin_cmd = is_builtin(block->command[0]);
	if (!*is_builtin_cmd)
	{
		exec_path = find_executable(block->command[0], env);
		if (!exec_path)
		{
			ft_printf("minishell: %s: command not found\n", block->command[0]);
			return (0);
		}
		free(exec_path);
	}
	return (1);
}
