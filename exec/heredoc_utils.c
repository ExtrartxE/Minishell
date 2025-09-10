/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 10:46:40 by paboute           #+#    #+#             */
/*   Updated: 2025/04/30 11:41:47 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	process_exit_status_2(char *result, int *j)
{
	char	exit_str[12];
	int		k;

	snprintf(exit_str, 12, "%d", g_exit_status);
	k = 0;
	while (exit_str[k])
		result[(*j)++] = exit_str[k++];
}

void	process_env_var_2(char *result, int *j, char *var_name, char **env)
{
	int		env_index;
	char	*value;
	int		k;

	env_index = -1;
	k = 0;
	while (env[k])
	{
		if (ft_strncmp(env[k], var_name, ft_strlen(var_name)) == 0
			&& env[k][ft_strlen(var_name)] == '=')
		{
			env_index = k;
			break ;
		}
		k++;
	}
	if (env_index != -1)
	{
		value = ft_strchr(env[env_index], '=') + 1;
		k = 0;
		while (value[k])
			result[(*j)++] = value[k++];
	}
}

int	validate_heredoc_args(t_delim delim)
{
	if (delim.num_delimiters <= 0 || !delim.delimiters || !delim.delimiters[0])
		return (0);
	return (1);
}

int	handle_heredoc_parent(pid_t pid, int fd[2], int *status)
{
	waitpid(pid, status, 0);
	close(fd[1]);
	return (fd[0]);
}

int	handle_heredoc_fork_error(char *delimiter, int fd[2],
		void (*old_sigint)(int), void (*old_sigquit)(int))
{
	perror("fork");
	close(fd[0]);
	close(fd[1]);
	restore_heredoc_signals(old_sigint, old_sigquit);
	free(delimiter);
	return (-1);
}
