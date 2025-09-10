/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipes_exec5.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 11:32:41 by paboute           #+#    #+#             */
/*   Updated: 2025/05/01 11:33:42 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_builtin_command(t_CommandBlock *block)
{
	return (is_builtin(block->command[0]));
}

void	prepare_child_environment(t_pipe_ctx *ctx, t_child_ctx *child_ctx)
{
	t_child_out_ctx	out_ctx;

	child_ctx->command = ctx->blocks[ctx->i].command;
	configure_child_process(child_ctx);
	setup_child_io(ctx);
	out_ctx.output_file = ctx->blocks[ctx->i].output_file;
	out_ctx.append_mode = ctx->blocks[ctx->i].append_mode;
	out_ctx.i = ctx->i;
	out_ctx.block_count = ctx->block_count;
	out_ctx.pipefd[0][0] = ctx->pipefd[0][0];
	out_ctx.pipefd[0][1] = ctx->pipefd[0][1];
	out_ctx.pipefd[1][0] = ctx->pipefd[1][0];
	out_ctx.pipefd[1][1] = ctx->pipefd[1][1];
	setup_child_output(&out_ctx);
	close_all_pipe_fds(ctx);
}

void	exit_in_pipe(char **args)
{
	int	arg_count;
	int	is_numeric;

	arg_count = count_args(args);
	if (arg_count > 2)
		print_too_many_args();
	else if (arg_count == 2)
	{
		is_numeric = check_is_numeric(args[1]);
		if (!is_numeric)
			handle_exit_non_numeric(args[1]);
		else
			handle_exit_arg_numeric(args[1], &g_exit_status);
	}
}

void	exit_not_in_pipe_numeric_arg(char **args, int *real_exit_status)
{
	int	exit_status;
	int	is_numeric;

	is_numeric = check_is_numeric(args[1]);
	if (!is_numeric)
	{
		ft_printf("minishell: exit: %s: numeric argument required\n", args[1]);
		*real_exit_status = 255;
		g_exit_status = 1000;
	}
	else
	{
		exit_status = ft_atoi(args[1]);
		*real_exit_status = exit_status & 0xFF;
	}
}

void	exit_not_in_pipe(char **args)
{
	int	arg_count;
	int	real_exit_status;

	real_exit_status = 0;
	arg_count = count_args(args);
	if (arg_count > 2)
	{
		print_too_many_args();
		return ;
	}
	if (arg_count == 2)
		exit_not_in_pipe_numeric_arg(args, &real_exit_status);
	g_exit_status = 1000 + real_exit_status;
}
