/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipline1.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 10:36:12 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/24 10:36:26 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	allocate_block_command(t_CommandBlock *blocks, int i, int cmd_arg_count)
{
	blocks[i].command = malloc(sizeof(char *) * (cmd_arg_count + 1));
	if (!blocks[i].command)
		return ;
	blocks[i].command[cmd_arg_count] = NULL;
}

void	extract_command_args(t_token *block_start, t_token *block_end,
		t_CommandBlock *block, int i)
{
	t_token	*temp;
	int		cmd_idx;
	int		skip_next;

	temp = block_start;
	cmd_idx = 0;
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
		{
			if (block[i].command)
				block[i].command[cmd_idx++] = ft_strdup(temp->value);
		}
		temp = temp->next;
	}
}

void	extract_redirection_info(t_token *block_start, t_token *block_end,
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
		if (temp->type == INPUT && temp->next && temp->next->type == ARG)
		{
			if (block[i].input_file)
				free(block[i].input_file);
			block[i].input_file = ft_strdup(temp->next->value);
			skip_next = 1;
		}
		temp = temp->next;
	}
}

void	extract_output_redirect(t_token *block_start, t_token *block_end,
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
		if (temp->type == TRUNC && temp->next && temp->next->type == ARG)
		{
			if (block[i].output_file)
				free(block[i].output_file);
			block[i].output_file = ft_strdup(temp->next->value);
			block[i].append_mode = 0;
			skip_next = 1;
		}
		temp = temp->next;
	}
}

void	extract_append_redirect(t_token *block_start, t_token *block_end,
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
		if (temp->type == JOIN && temp->next && temp->next->type == ARG)
		{
			if (block[i].output_file)
				free(block[i].output_file);
			block[i].output_file = ft_strdup(temp->next->value);
			block[i].append_mode = 1;
			skip_next = 1;
		}
		temp = temp->next;
	}
}
