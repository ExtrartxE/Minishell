/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 10:35:20 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/24 10:35:47 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_str_array(char **array)
{
	int	i;

	if (!array)
		return ;
	i = 0;
	while (array[i])
		free(array[i++]);
	free(array);
}

int	setup_command_blocks(t_token *tokens, t_CommandBlock **blocks,
		int *block_count)
{
	t_token	*current;
	int		i;

	*block_count = 1;
	current = tokens;
	while (current)
	{
		if (current->type == PIPE)
			(*block_count)++;
		current = current->next;
	}
	*blocks = malloc(sizeof(t_CommandBlock) * (*block_count));
	if (!*blocks)
		return (0);
	i = 0;
	while (i < *block_count)
	{
		(*blocks)[i].command = NULL;
		(*blocks)[i].input_file = NULL;
		(*blocks)[i].output_file = NULL;
		(*blocks)[i].append_mode = 0;
		(*blocks)[i].heredoc_delimiter = NULL;
		i++;
	}
	return (1);
}

t_token	*find_block_boundaries(t_token *current, t_token **block_end)
{
	t_token	*block_start;

	block_start = current;
	*block_end = current;
	while (*block_end && (*block_end)->type != PIPE)
		*block_end = (*block_end)->next;
	return (block_start);
}

int	count_command_block_args(t_token *block_start, t_token *block_end)
{
	t_token	*temp;
	int		cmd_arg_count;
	int		skip_next;

	temp = block_start;
	cmd_arg_count = 0;
	skip_next = 0;
	while (temp && temp != block_end)
	{
		if (skip_next)
		{
			skip_next = 0;
			temp = temp->next;
			continue ;
		}
		if (temp->type == INPUT || temp->type == TRUNC || temp->type == JOIN
			|| temp->type == HEREDOC)
			skip_next = 1;
		else if (temp->type == CMD || temp->type == ARG)
			cmd_arg_count++;
		temp = temp->next;
	}
	return (cmd_arg_count);
}

void	cleanup_command_blocks(t_CommandBlock *blocks, int j)
{
	int	k;

	if (blocks[j].command)
	{
		k = 0;
		while (blocks[j].command[k])
			free(blocks[j].command[k++]);
		free(blocks[j].command);
	}
}
