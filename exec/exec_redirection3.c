/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_redirection3.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/05 10:00:00 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/30 11:56:46 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	clean_resources_output(char *cleaned_filename,
		t_output_files *files)
{
	free(cleaned_filename);
	if (*(files->error_filename))
		free(*(files->error_filename));
	if (*(files->heredoc_fd) != -1)
		close(*(files->heredoc_fd));
}

int	open_output_file(t_token *current, int is_last_output, int *output_fd)
{
	char	*cleaned_filename;
	int		flags;
	int		fd;

	cleaned_filename = remove_quotes_from_arg(current->next->value);
	if (!cleaned_filename)
		cleaned_filename = ft_strdup(current->next->value);
	if (current->type == TRUNC)
		flags = O_WRONLY | O_CREAT | O_TRUNC;
	else
		flags = O_WRONLY | O_CREAT | O_APPEND;
	fd = open(cleaned_filename, flags, 0644);
	if (fd < 0)
	{
		perror("Output redirection failed");
		free(cleaned_filename);
		g_exit_status = 1;
		return (0);
	}
	if (is_last_output)
		*output_fd = fd;
	else
		close(fd);
	free(cleaned_filename);
	return (1);
}

t_token	*find_next_output_token(t_token *current)
{
	t_token	*prev;
	t_token	*tmp;

	prev = NULL;
	tmp = current->next;
	while (tmp)
	{
		if ((tmp->type == TRUNC || tmp->type == JOIN) && tmp->next)
		{
			prev = tmp;
			break ;
		}
		tmp = tmp->next;
	}
	return (prev);
}

int	setup_output_file2(t_token *last_output, int *output_fd, int *heredoc_fd,
		char **error_filename)
{
	t_output_files	files;
	t_token			*current;
	t_token			*prev;

	files.heredoc_fd = heredoc_fd;
	files.error_filename = error_filename;
	current = last_output;
	while (current)
	{
		if (current->type == TRUNC || current->type == JOIN)
		{
			if (!open_output_file(current, current == last_output, output_fd))
			{
				clean_resources_output(NULL, &files);
				return (0);
			}
		}
		prev = find_next_output_token(current);
		current = prev;
	}
	return (1);
}

void	redirect_fds(int input_fd, int output_fd, int heredoc_fd)
{
	if (heredoc_fd != -1)
		dup2(heredoc_fd, STDIN_FILENO);
	else if (input_fd != -1)
		dup2(input_fd, STDIN_FILENO);
	if (output_fd != -1)
		dup2(output_fd, STDOUT_FILENO);
}
