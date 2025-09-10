/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipes_child2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 11:50:49 by paboute           #+#    #+#             */
/*   Updated: 2025/04/30 16:39:12 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	pipes_child_setup_stdin(int heredoc_fd, char *input_file, int in_fd,
		int i)
{
	int	fd;

	if (heredoc_fd >= 0)
	{
		dup2(heredoc_fd, STDIN_FILENO);
	}
	else if (input_file)
	{
		fd = open(input_file, O_RDONLY);
		if (fd < 0)
		{
			perror("Input redirection failed");
			exit(EXIT_FAILURE);
		}
		dup2(fd, STDIN_FILENO);
		close(fd);
	}
	else if (i > 0)
		dup2(in_fd, STDIN_FILENO);
}

void	pipes_child_setup_stdout(t_stdout_params *params, int i)
{
	int	fd;
	int	flags;

	if (params->output_file)
	{
		if (params->append_mode)
			flags = O_WRONLY | O_CREAT | O_APPEND;
		else
			flags = O_WRONLY | O_CREAT | O_TRUNC;
		fd = open(params->output_file, flags, 0644);
		if (fd < 0)
		{
			perror("Output redirection failed");
			exit(EXIT_FAILURE);
		}
		dup2(fd, STDOUT_FILENO);
		close(fd);
	}
	else if (i < params->block_count - 1)
		dup2((*(params->pipefd))[i % 2][1], STDOUT_FILENO);
}

void	handle_quote_char(char *arg, char *processed, t_quote_params *params)
{
	if ((arg[params->i] == '\'' || arg[params->i] == '"') && !params->in_quotes)
	{
		params->in_quotes = 1;
		params->quote_type = arg[params->i];
		(params->i)++;
	}
	else if (arg[params->i] == params->quote_type && params->in_quotes)
	{
		params->in_quotes = 0;
		params->quote_type = 0;
		(params->i)++;
	}
	else
		processed[(params->j)++] = arg[(params->i)++];
}

char	*prepare_quote_processing(char *arg)
{
	int		len;
	char	*processed;

	len = ft_strlen(arg);
	if (!ft_strchr(arg, '\'') && !ft_strchr(arg, '"'))
		return (ft_strdup(arg));
	processed = malloc(len + 1);
	if (!processed)
		return (NULL);
	return (processed);
}
