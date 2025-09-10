/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_redirection4.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 11:54:25 by paboute           #+#    #+#             */
/*   Updated: 2025/04/30 13:13:55 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	find_redirection_tokens(t_token *tokens, t_token **last_input,
		t_token **last_output)

{
	t_token	*current;

	*last_input = NULL;
	*last_output = NULL;
	current = tokens;
	while (current)
	{
		if ((current->type == INPUT || current->type == HEREDOC)
			&& current->next && current->next->type == ARG)
			*last_input = current;
		else if ((current->type == TRUNC || current->type == JOIN)
			&& current->next && current->next->type == ARG)
			*last_output = current;
		current = current->next;
	}
}

static void	process_input_file_token(t_token *token, t_err_check *err_check)
{
	char	*cleaned_filename;
	int		tmp_fd;

	cleaned_filename = remove_quotes_from_arg(token->next->value);
	if (!cleaned_filename)
		cleaned_filename = ft_strdup(token->next->value);
	tmp_fd = open(cleaned_filename, O_RDONLY);
	if (tmp_fd < 0)
	{
		*(err_check->has_error) = 1;
		if (*(err_check->error_filename))
			free(*(err_check->error_filename));
		*(err_check->error_filename) = ft_strdup(cleaned_filename);
	}
	else
		close(tmp_fd);
	free(cleaned_filename);
}

int	process_input_files(t_token *tokens, t_err_check *err_check)
{
	t_token	*current;

	current = tokens;
	while (current)
	{
		if (current->type == INPUT && current->next
			&& current->next->type == ARG)
		{
			process_input_file_token(current, err_check);
		}
		current = current->next;
	}
	return (1);
}

static t_redir_setup	init_redir_setup(t_token *tokens, t_io_setup *io)
{
	t_redir_setup	setup;
	t_token			*last_input;
	t_token			*last_output;

	find_redirection_tokens(tokens, &last_input, &last_output);
	setup.tokens = tokens;
	setup.last_input = last_input;
	setup.last_output = last_output;
	setup.input_fd = io->input_fd;
	setup.output_fd = io->output_fd;
	setup.heredoc_fd = io->heredoc_fd;
	return (setup);
}

int	initialize_redirection(t_token *tokens, t_io_setup *io, t_err_setup *errs,
		t_redir_setup *setup)
{
	t_err_check			err_check;
	t_heredoc_config	heredoc_config;

	*(errs->has_error) = 0;
	*(errs->error_filename) = NULL;
	*(io->input_fd) = -1;
	*(io->output_fd) = -1;
	*(io->heredoc_fd) = -1;
	*setup = init_redir_setup(tokens, io);
	err_check.has_error = errs->has_error;
	err_check.error_filename = errs->error_filename;
	if (!process_input_files(tokens, &err_check))
		return (cleanup_redir_err(errs->error_filename, io->output_fd,
				io->heredoc_fd));
	heredoc_config.last_input = setup->last_input;
	heredoc_config.has_error = *(errs->has_error);
	heredoc_config.env = errs->env;
	heredoc_config.error_filename = errs->error_filename;
	if (!process_heredocs2(setup->tokens, io->heredoc_fd, &heredoc_config))
		return (0);
	return (1);
}
