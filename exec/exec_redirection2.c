/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_redirection2.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 10:30:46 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/30 16:37:22 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	cleanup_redir_err(char **error_filename, int *output_fd, int *heredoc_fd)
{
	if (*error_filename)
		free(*error_filename);
	if (*output_fd != -1)
		close(*output_fd);
	if (*heredoc_fd != -1)
		close(*heredoc_fd);
	return (0);
}

static void	free_resources_err(char *cleaned_filename, t_input_files *files)
{
	free(cleaned_filename);
	if (*(files->error_filename))
		free(*(files->error_filename));
	if (*(files->output_fd) != -1)
		close(*(files->output_fd));
	if (*(files->heredoc_fd) != -1)
		close(*(files->heredoc_fd));
	g_exit_status = 1;
}

int	setup_input_file2(t_token *last_input, int *input_fd,
		t_input_config *config)
{
	char			*cleaned_filename;
	t_input_files	files;

	files.output_fd = config->output_fd;
	files.heredoc_fd = config->heredoc_fd;
	files.error_filename = config->error_filename;
	cleaned_filename = remove_quotes_from_arg(last_input->next->value);
	if (!cleaned_filename)
		cleaned_filename = ft_strdup(last_input->next->value);
	*input_fd = open(cleaned_filename, O_RDONLY);
	if (*input_fd < 0)
	{
		ft_printf("minishell: %s: No such file or directory\n",
			cleaned_filename);
		free_resources_err(cleaned_filename, &files);
		return (0);
	}
	free(cleaned_filename);
	return (1);
}

int	handle_input_error(int *output_fd, int *heredoc_fd, char **error_filename)
{
	ft_printf("minishell: %s: No such file or directory\n", *error_filename);
	if (*output_fd != -1)
		close(*output_fd);
	if (*heredoc_fd != -1)
		close(*heredoc_fd);
	g_exit_status = 1;
	if (*error_filename)
		free(*error_filename);
	return (0);
}

int	setup_redirections(t_token *tokens, int *redir_fds, char **env)
{
	char		*error_filename;
	int			has_error;
	t_io_setup	io;
	t_err_setup	errs;

	io.input_fd = &redir_fds[0];
	io.output_fd = &redir_fds[1];
	io.heredoc_fd = &redir_fds[2];
	errs.has_error = &has_error;
	errs.error_filename = &error_filename;
	errs.env = env;
	if (!setup_redirection_files(tokens, &io, &errs))
		return (0);
	return (1);
}
