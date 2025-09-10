/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_exit_exec.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 17:35:52 by paboute           #+#    #+#             */
/*   Updated: 2025/05/01 11:33:00 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*strip_quotes(char *str)
{
	int		len;
	char	*new_str;

	if (!str)
		return (NULL);
	len = ft_strlen(str);
	if (len >= 2 && ((str[0] == '"' && str[len - 1] == '"') || (str[0] == '\''
				&& str[len - 1] == '\'')))
	{
		new_str = ft_substr(str, 1, len - 2);
		return (new_str);
	}
	return (ft_strdup(str));
}

static int	is_valid_numeric_str(char *str)
{
	int	i;

	i = 0;
	if (!str || !*str)
		return (0);
	if (str[i] == '+' || str[i] == '-')
		i++;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	return (1);
}

static int	validate_exit_arg(char **args, int *exit_code)
{
	char	*clean_arg;

	clean_arg = strip_quotes(args[1]);
	if (!clean_arg)
	{
		ft_putstr_fd("minishell: exit: memory allocation error\n", 2);
		*exit_code = 1;
		return (0);
	}
	if (!is_valid_numeric_str(clean_arg))
	{
		ft_putstr_fd("minishell: exit: numeric argument required\n", 2);
		free(clean_arg);
		*exit_code = 2;
		return (0);
	}
	*exit_code = ft_atoi(clean_arg) & 0xFF;
	free(clean_arg);
	if (args[2])
	{
		ft_putstr_fd("minishell: exit: too many arguments\n", 2);
		*exit_code = 1;
		return (2);
	}
	return (1);
}

static void	process_exit_result(int result, int exit_code, int in_pipe)
{
	if (result == 1)
	{
		if (!in_pipe)
			g_exit_status = exit_code + 1000;
		else
			g_exit_status = exit_code;
	}
	else if (result == 2)
		g_exit_status = exit_code;
	else
	{
		if (!in_pipe)
			g_exit_status = exit_code + 1000;
		else
			g_exit_status = exit_code;
	}
}

void	execute_exit(char **args, int in_pipe)
{
	int	exit_code;
	int	result;

	if (!in_pipe)
		ft_putstr_fd("exit\n", 1);
	if (!args[1])
	{
		if (!in_pipe)
			g_exit_status += 1000;
		return ;
	}
	result = validate_exit_arg(args, &exit_code);
	process_exit_result(result, exit_code, in_pipe);
}
