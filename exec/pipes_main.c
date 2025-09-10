/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipes_main.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:41:09 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/30 17:28:24 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*process_quoted_arg(char *arg)
{
	t_quote_params	params;
	char			*processed;

	params.i = 0;
	params.j = 0;
	params.in_quotes = 0;
	params.quote_type = 0;
	processed = prepare_quote_processing(arg);
	if (!processed)
		return (NULL);
	if (!ft_strchr(arg, '\'') && !ft_strchr(arg, '"'))
		return (processed);
	while (arg[params.i])
	{
		handle_quote_char(arg, processed, &params);
	}
	processed[params.j] = '\0';
	return (processed);
}

void	prepare_command_blocks(char *input, t_CommandBlock **blocks,
		int *block_count)
{
	char	*token;
	int		count;

	count = 0;
	token = ft_strtok(&input, "|");
	while (token != NULL)
	{
		*blocks = realloc(*blocks, (count + 1) * sizeof(t_CommandBlock));
		(*blocks)[count].command = malloc(2 * sizeof(char *));
		if (!(*blocks)[count].command)
			return ;
		(*blocks)[count].command[0] = strdup(token);
		(*blocks)[count].command[1] = NULL;
		(*blocks)[count].input_file = NULL;
		(*blocks)[count].output_file = NULL;
		(*blocks)[count].append_mode = 0;
		(*blocks)[count].heredoc_delimiter = NULL;
		if (strchr(token, '<') != NULL)
			(*blocks)[count].input_file = strdup("infile");
		if (strchr(token, '>') != NULL)
			(*blocks)[count].output_file = strdup("outfile");
		count++;
		token = ft_strtok(NULL, "|");
	}
	*block_count = count;
}

void	handle_pipeline(char *input, t_data *data)
{
	t_CommandBlock	*blocks;
	int				block_count;
	int				exit_status;
	int				i;

	blocks = NULL;
	block_count = 0;
	prepare_command_blocks(input, &blocks, &block_count);
	if (block_count > 0)
	{
		exit_status = pipes_execute_pipeline(blocks, block_count, data);
		g_exit_status = exit_status;
		i = 0;
		while (i < block_count)
		{
			free(blocks[i].command[0]);
			free(blocks[i].command);
			i++;
		}
		free(blocks);
	}
}

char	**dup_cmd_args(char **cmd_args)
{
	int		count;
	char	**new_args;
	int		i;

	count = 0;
	while (cmd_args[count])
		count++;
	new_args = malloc(sizeof(char *) * (count + 1));
	if (!new_args)
		return (NULL);
	i = 0;
	while (i < count)
	{
		new_args[i] = ft_strdup(cmd_args[i]);
		if (!new_args[i])
		{
			while (i > 0)
				free(new_args[--i]);
			free(new_args);
			return (NULL);
		}
		i++;
	}
	new_args[count] = NULL;
	return (new_args);
}

int	pipes_setup_pipe_fds(int pipefd[2][2], int i, int block_count)
{
	if (i < block_count - 1)
	{
		if (pipe(pipefd[i % 2]) < 0)
		{
			perror("Pipe creation failed");
			return (0);
		}
	}
	return (1);
}
