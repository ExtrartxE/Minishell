/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_child.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:34:18 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/30 12:01:59 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	is_delimiter_match(char *line, char *delimiter)
{
	return (ft_strncmp(line, delimiter, ft_strlen(delimiter)) == 0
		&& ft_strlen(line) == ft_strlen(delimiter));
}

static char	*process_heredoc_line(char *line, int expand_vars, char **env)
{
	char	*processed_line;

	if (expand_vars && ft_strchr(line, '$'))
	{
		processed_line = special_heredoc_expansion(line, env);
		if (processed_line)
		{
			free(line);
			line = processed_line;
		}
	}
	return (line);
}

static void	write_line_to_fd(char *line, int fd)
{
	ft_putstr_fd(line, fd);
	ft_putstr_fd("\n", fd);
}

static void	process_heredoc_input(t_heredoc_params *params)
{
	char	*line;

	while (1)
	{
		line = readline("> ");
		if (!line)
		{
			close(params->fd[1]);
			free(params->delimiter);
			exit(0);
		}
		if (is_delimiter_match(line, params->delimiter))
		{
			free(line);
			break ;
		}
		if (params->is_last_heredoc)
		{
			line = process_heredoc_line(line, params->expand_vars, params->env);
			write_line_to_fd(line, params->fd[1]);
		}
		free(line);
	}
}

void	handle_heredoc_child(t_heredoc_params *params)
{
	struct termios	term;

	close(params->fd[0]);
	child_heredoc_signal_setup();
	tcgetattr(STDIN_FILENO, &term);
	term.c_lflag |= 0001000;
	tcsetattr(STDIN_FILENO, TCSANOW, &term);
	process_heredoc_input(params);
	close(params->fd[1]);
	free(params->delimiter);
	exit(0);
}
