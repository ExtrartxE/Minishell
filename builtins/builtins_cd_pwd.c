/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_cd_pwd.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 17:12:47 by paboute           #+#    #+#             */
/*   Updated: 2025/04/30 13:31:33 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*get_target_dir(char **args, t_data *data, int arg_count)
{
	char	*dir;

	dir = NULL;
	if (arg_count == 1 || (arg_count > 1 && !ft_strncmp(args[1], "--", 3)))
	{
		dir = get_env_value("HOME", data->env);
		if (!dir)
			ft_putstr_fd("minishell: cd: HOME not set\n", 2);
	}
	else if (!ft_strncmp(args[1], "-", 2))
	{
		dir = get_env_value("OLDPWD", data->env);
		if (!dir)
			ft_putstr_fd("minishell: cd: OLDPWD not set\n", 2);
		else
			ft_printf("%s\n", dir);
	}
	else
		dir = args[1];
	return (dir);
}

static int	validate_args(int arg_count)
{
	if (arg_count > 2)
	{
		ft_putstr_fd("minishell: cd: too many arguments\n", 2);
		return (0);
	}
	return (1);
}

void	execute_cd(char **args, t_data *data)
{
	char	current_dir[1024];
	char	*new_dir;
	int		arg_count;

	if (!getcwd(current_dir, sizeof(current_dir)))
		return (perror("minishell: cd"), (void)(g_exit_status = 1));
	arg_count = 0;
	while (args[arg_count])
		arg_count++;
	if (!validate_args(arg_count))
		return ((void)(g_exit_status = 1));
	new_dir = get_target_dir(args, data, arg_count);
	if (!new_dir)
		return ((void)(g_exit_status = 1));
	if (chdir(new_dir) != 0)
		return (perror("minishell: cd"), (void)(g_exit_status = 1));
	g_exit_status = 0;
}

void	builtin_pwd(void)
{
	char	cwd[1024];

	if (getcwd(cwd, sizeof(cwd)))
		ft_printf("%s\n", cwd);
	else
		perror("pwd");
}
