/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_redirection5.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 11:57:24 by paboute           #+#    #+#             */
/*   Updated: 2025/04/30 12:01:14 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	setup_heredoc_fd(t_token *current, t_hd_setup *hd_setup)
{
	t_delim	delim;
	int		tmp_fd;

	delim.num_delimiters = 1;
	delim.delimiters = malloc(sizeof(char *));
	if (!delim.delimiters)
		return (0);
	delim.delimiters[0] = ft_strdup(current->next->value);
	if (current == hd_setup->last_input && !hd_setup->has_error)
	{
		*(hd_setup->heredoc_fd) = handle_heredocs(delim, hd_setup->env, 1);
		if (*(hd_setup->heredoc_fd) < 0)
			return (free(delim.delimiters[0]), free(delim.delimiters), 0);
	}
	else
	{
		tmp_fd = handle_heredocs(delim, hd_setup->env, 0);
		if (tmp_fd >= 0)
			close(tmp_fd);
	}
	free(delim.delimiters[0]);
	free(delim.delimiters);
	return (1);
}

int	process_heredocs(t_token *tokens, t_hd_setup *hd_setup)
{
	t_token	*current;

	current = tokens;
	while (current)
	{
		if (current->type == HEREDOC && current->next
			&& current->next->type == ARG)
		{
			if (!setup_heredoc_fd(current, hd_setup))
				return (0);
		}
		current = current->next;
	}
	return (1);
}

int	process_heredocs2(t_token *tokens, int *heredoc_fd,
		t_heredoc_config *config)
{
	t_hd_setup	hd_setup;

	hd_setup.last_input = config->last_input;
	hd_setup.has_error = config->has_error;
	hd_setup.heredoc_fd = heredoc_fd;
	hd_setup.env = config->env;
	if (!process_heredocs(tokens, &hd_setup))
		return (cleanup_redir_err(config->error_filename, NULL, heredoc_fd));
	return (1);
}

void	process_heredoc_setup(int block_count, int *heredoc_fds)
{
	int	i;

	i = 0;
	while (i < block_count)
	{
		heredoc_fds[i] = -1;
		i++;
	}
}

int	close_heredocs_on_fail(int i, int *heredoc_fds)
{
	int	j;

	perror("Heredoc failed");
	j = 0;
	while (j < i)
	{
		if (heredoc_fds[j] >= 0)
			close(heredoc_fds[j]);
		j++;
	}
	return (0);
}
