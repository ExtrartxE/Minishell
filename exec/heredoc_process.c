/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_process.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:33:08 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/23 14:44:58 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*process_heredoc_delimiter(char *delimiter, int *expand_vars)
{
	char	*cleaned_delimiter;
	size_t	len;

	len = ft_strlen(delimiter);
	*expand_vars = 1;
	if (len >= 2 && ((delimiter[0] == '\'' && delimiter[len - 1] == '\'')
			|| (delimiter[0] == '"' && delimiter[len - 1] == '"')))
	{
		cleaned_delimiter = ft_substr(delimiter, 1, len - 2);
		*expand_vars = 0;
	}
	else
	{
		cleaned_delimiter = ft_strdup(delimiter);
	}
	return (cleaned_delimiter);
}

int	create_heredoc_pipe(int fd[2])
{
	if (pipe(fd) == -1)
	{
		perror("pipe");
		return (0);
	}
	return (1);
}

void	close_heredoc_pipe(int fd[2], int keep_read)
{
	close(fd[1]);
	if (!keep_read)
		close(fd[0]);
}

int	process_heredoc_status(int status, int fd[2])
{
	if (WIFSIGNALED(status) || (WIFEXITED(status)
			&& WEXITSTATUS(status) == 130))
	{
		close(fd[0]);
		g_exit_status = 130;
		if (pipe(fd) == -1)
			return (-1);
		close(fd[1]);
		return (fd[0]);
	}
	return (fd[0]);
}

void	cleanup_heredoc_resources(char *delimiter)
{
	free(delimiter);
}
