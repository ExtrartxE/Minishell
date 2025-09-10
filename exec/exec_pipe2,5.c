/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe2,5.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/25 10:51:35 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/30 12:15:35 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	init_pipe_execution(t_pipe_init_params *params)
{
	t_pipe_init_context2	ctx;

	ctx.pids = params->pids;
	ctx.heredoc_fds = params->heredoc_fds;
	ctx.block_count = params->block_count;
	ctx.old_sigint = params->old_sigint;
	ctx.old_sigquit = params->old_sigquit;
	pipes_init_pipe_execution(&ctx);
}

void	setup_child_io_context(t_exec_ctx *ctx, t_CommandBlock *blocks, int i,
		int *heredoc_fds)
{
	ctx->blocks = blocks;
	ctx->i = i;
	ctx->heredoc_fd = heredoc_fds[i];
	ctx->input_file = blocks[i].input_file;
	ctx->output_file = blocks[i].output_file;
	ctx->append_mode = blocks[i].append_mode;
}

void	setup_child_output2(t_child_output_params *params, int i)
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
		dup2(params->pipefd[i % 2][1], STDOUT_FILENO);
}

void	extract_heredoc_delim(t_token *block_start, t_token *block_end,
	t_CommandBlock *block, int i)
{
	t_token	*temp;
	int		skip_next;

	temp = block_start;
	skip_next = 0;
	while (temp && temp != block_end)
	{
		if (skip_next)
		{
			skip_next = 0;
			temp = temp->next;
			continue ;
		}
		if (temp->type == HEREDOC && temp->next && temp->next->type == ARG)
		{
			if (block[i].heredoc_delimiter)
				free(block[i].heredoc_delimiter);
			block[i].heredoc_delimiter = ft_strdup(temp->next->value);
			skip_next = 1;
		}
		temp = temp->next;
	}
}

void	process_command_block(t_token *block_start, t_token *block_end,
	t_CommandBlock *blocks, int i)
{
	int	cmd_arg_count;

	cmd_arg_count = count_command_block_args(block_start, block_end);
	if (cmd_arg_count > 0)
		allocate_block_command(blocks, i, cmd_arg_count);
	extract_command_args(block_start, block_end, blocks, i);
	extract_redirection_info(block_start, block_end, blocks, i);
	extract_output_redirect(block_start, block_end, blocks, i);
	extract_append_redirect(block_start, block_end, blocks, i);
	extract_heredoc_delim(block_start, block_end, blocks, i);
}
