/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/17 10:29:59 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/30 17:27:06 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int			g_exit_status = 0;

static void	cleanup_data(t_data *data)
{
	int	i;

	i = 0;
	while (data->env[i])
	{
		free(data->env[i]);
		i++;
	}
	free(data->env);
	free_tokens(&data->tokens);
}

static int	init_shell(t_data *data, char **envp)
{
	data->env = duplicate_env(envp);
	data->tokens = NULL;
	data->child_pid = 0;
	if (!data->env)
	{
		ft_printf("Error: Failed to initialize environment\n");
		return (0);
	}
	handle_shell_level(data);
	setup_signal_handlers();
	return (1);
}

static int	process_command(t_data *data, char *buffer)
{
	int	exit_flag;

	exit_flag = 0;
	data->tokens = tokenize(buffer, data->env);
	if (!data->tokens && ft_strlen(buffer) > 0)
		return (0);
	data->commands = build_command_list(data->tokens);
	if (!data->commands)
	{
		free_tokens(&data->tokens);
		return (0);
	}
	execute_command(buffer, data);
	if (g_exit_status >= 1000)
		exit_flag = 1;
	free_tokens(&data->tokens);
	free_commands(&data->commands);
	return (exit_flag);
}

static int	shell_loop(t_data *data)
{
	char	*buffer;
	int		exit_flag;

	while (1)
	{
		buffer = readline("minishell> ");
		if (buffer == NULL)
		{
			ft_printf("exit\n");
			g_exit_status = 0;
			return (0);
		}
		if (ft_strlen(buffer) > 0)
			add_history(buffer);
		exit_flag = process_command(data, buffer);
		free(buffer);
		if (exit_flag)
			return (g_exit_status - 1000);
	}
}

int	main(int argc, char **argv, char **envp)
{
	t_data	data;
	int		exit_code;

	if (argc != 1)
	{
		printf("minishell: %s: No such file or directory\n", argv[1]);
		return (127);
	}
	if (!init_shell(&data, envp))
		return (1);
	exit_code = shell_loop(&data);
	cleanup_data(&data);
	return (exit_code);
}
