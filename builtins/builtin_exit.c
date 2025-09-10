/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_exit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 17:18:21 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/28 14:32:23 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	check_is_numeric(char *arg)
{
	int	i;

	if (!arg)
		return (0);
	i = 0;
	if (arg[i] == '+' || arg[i] == '-')
		i++;
	if (!arg[i])
		return (0);
	while (arg[i])
	{
		if (!ft_isdigit(arg[i]))
			return (0);
		i++;
	}
	return (1);
}

void	handle_exit_non_numeric(char *arg)
{
	ft_printf("minishell: exit: %s: numeric argument required\n", arg);
	g_exit_status = 2;
	exit(2);
}

void	handle_exit_arg_numeric(char *arg, int *exit_status)
{
	long long	num;
	char		*temp;

	temp = remove_quotes_from_arg(arg);
	if (!temp)
	{
		*exit_status = 1;
		return ;
	}
	num = ft_atoi(temp);
	free(temp);
	*exit_status = (int)(num % 256);
	if (*exit_status < 0)
		*exit_status += 256;
}

int	count_args(char **args)
{
	int	arg_count;

	arg_count = 0;
	while (args[arg_count])
		arg_count++;
	return (arg_count);
}

void	print_too_many_args(void)
{
	ft_printf("minishell: exit: too many arguments\n");
	g_exit_status = 1;
}
