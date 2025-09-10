/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_exit_exec2.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 17:35:59 by paboute           #+#    #+#             */
/*   Updated: 2025/04/28 17:42:14 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_clean_arg(char *arg)
{
	char	*clean_arg;

	clean_arg = remove_quotes_from_arg(arg);
	if (!clean_arg)
		clean_arg = ft_strdup(arg);
	return (clean_arg);
}

int	handle_multiple_args_exit(char **args)
{
	if (count_args(args) > 2)
	{
		print_too_many_args();
		g_exit_status = 1;
		return (1);
	}
	return (0);
}

int	process_exit_args(char **args, int *exit_status)
{
	char	*clean_arg;

	if (count_args(args) <= 1)
		return (0);
	clean_arg = get_clean_arg(args[1]);
	if (!check_is_numeric(clean_arg))
	{
		free(clean_arg);
		handle_exit_non_numeric(args[1]);
	}
	handle_exit_arg_numeric(clean_arg, exit_status);
	free(clean_arg);
	return (handle_multiple_args_exit(args));
}
