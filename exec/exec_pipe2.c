/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 10:36:47 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/30 10:31:26 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_command_args(char **command)
{
	int	j;

	if (!command)
		return ;
	j = 0;
	while (command[j])
	{
		free(command[j]);
		command[j] = NULL;
		j++;
	}
	free(command);
}

void	free_command_block_content(t_CommandBlock *block)
{
	if (!block)
		return ;
	if (block->command)
	{
		free_command_args(block->command);
		block->command = NULL;
	}
	if (block->input_file)
	{
		free(block->input_file);
		block->input_file = NULL;
	}
	if (block->output_file)
	{
		free(block->output_file);
		block->output_file = NULL;
	}
	if (block->heredoc_delimiter)
	{
		free(block->heredoc_delimiter);
		block->heredoc_delimiter = NULL;
	}
}

void	free_command_blocks(t_CommandBlock *blocks, int block_count)
{
	int	i;

	if (!blocks)
		return ;
	i = 0;
	while (i < block_count)
	{
		free_command_block_content(&blocks[i]);
		i++;
	}
	free(blocks);
}

void	find_blocks_and_process(t_token *tokens, t_CommandBlock *blocks,
		int block_count)
{
	t_token	*current;
	int		i;
	t_token	*block_start;
	t_token	*block_end;

	current = tokens;
	i = 0;
	while (current && i < block_count)
	{
		block_start = find_block_boundaries(current, &block_end);
		process_command_block(block_start, block_end, blocks, i);
		if (block_end)
			current = block_end->next;
		else
			current = NULL;
		i++;
	}
}

void	tokens_to_pipeline(t_token *tokens, t_data *data)
{
	t_CommandBlock	*blocks;
	int				block_count;

	if (!setup_command_blocks(tokens, &blocks, &block_count))
		return ;
	find_blocks_and_process(tokens, blocks, block_count);
	execute_pipeline(blocks, block_count, data);
	free_command_blocks(blocks, block_count);
}
