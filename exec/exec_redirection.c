/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_redirection.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 10:27:37 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/30 11:55:33 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	prepare_output_redirection(t_token *current, char **cleaned_filename)
{
	*cleaned_filename = remove_quotes_from_arg(current->next->value);
	if (!*cleaned_filename)
		*cleaned_filename = ft_strdup(current->next->value);
	if (!*cleaned_filename)
		return (0);
	return (1);
}

int	handle_output_redirection2(t_token *current, t_redir_setup *setup,
		t_io_setup *io, t_err_setup *errs)
{
	char	*cleaned_filename;
	int		flags;
	int		fd;

	if (!prepare_output_redirection(current, &cleaned_filename))
		return (cleanup_redir_err(errs->error_filename, io->output_fd,
				io->heredoc_fd));
	if (current->type == TRUNC)
		flags = O_WRONLY | O_CREAT | O_TRUNC;
	else
		flags = O_WRONLY | O_CREAT | O_APPEND;
	fd = open(cleaned_filename, flags, 0644);
	if (fd < 0)
	{
		perror("Output redirection failed");
		g_exit_status = 1;
		return (free(cleaned_filename), cleanup_redir_err(errs->error_filename,
				io->output_fd, io->heredoc_fd));
	}
	if (current == setup->last_output)
		*(io->output_fd) = fd;
	else
		close(fd);
	free(cleaned_filename);
	return (1);
}

int	handle_input_redirection(t_redir_setup *setup, t_io_setup *io,
		t_err_setup *errs)
{
	t_input_config	config;

	config.output_fd = io->output_fd;
	config.heredoc_fd = io->heredoc_fd;
	config.error_filename = errs->error_filename;
	if (setup->last_input && setup->last_input->type == INPUT
		&& !setup_input_file2(setup->last_input, io->input_fd, &config))
	{
		g_exit_status = 1;
		return (0);
	}
	if (*(errs->has_error) && setup->last_input
		&& setup->last_input->type == HEREDOC)
	{
		g_exit_status = 1;
		return (handle_input_error(io->output_fd, io->heredoc_fd,
				errs->error_filename));
	}
	if (*(errs->error_filename))
	{
		free(*(errs->error_filename));
		*(errs->error_filename) = NULL;
	}
	return (1);
}

int	process_output_redirections(t_token *tokens, t_redir_setup *setup,
		t_io_setup *io, t_err_setup *errs)
{
	t_token	*current;

	current = tokens;
	while (current)
	{
		if ((current->type == TRUNC || current->type == JOIN) && current->next)
		{
			if (!handle_output_redirection2(current, setup, io, errs))
				return (0);
		}
		current = current->next;
	}
	return (1);
}

int	setup_redirection_files(t_token *tokens, t_io_setup *io, t_err_setup *errs)
{
	t_redir_setup	setup;

	if (!initialize_redirection(tokens, io, errs, &setup))
		return (0);
	if (!process_output_redirections(tokens, &setup, io, errs))
		return (0);
	return (handle_input_redirection(&setup, io, errs));
}
