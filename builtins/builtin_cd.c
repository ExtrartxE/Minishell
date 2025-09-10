/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_cd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 17:19:27 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/28 13:49:37 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	update_pwd_vars(t_data *data, char *current_dir, char *new_dir)
{
	set_env_var(data, "OLDPWD", current_dir);
	set_env_var(data, "PWD", new_dir);
}

void	cd_to_dir(t_data *data, char *target_dir, char current_dir[1024])
{
	char	*clean_target;

	clean_target = remove_quotes_from_arg(target_dir);
	if (!clean_target)
		clean_target = ft_strdup(target_dir);
	if (chdir(clean_target) == -1)
	{
		ft_printf("minishell: cd: %s: No such file or directory\n",
			clean_target);
		g_exit_status = 1;
		free(clean_target);
		return ;
	}
	update_pwd_vars(data, current_dir, NULL);
	free(clean_target);
	g_exit_status = 0;
}

void	cd_to_home(t_data *data, char current_dir[1024])
{
	char	*home;
	char	*target_dir;

	home = getenv("HOME");
	if (home)
		target_dir = home;
	else
	{
		ft_printf("cd: HOME not set\n");
		return ;
	}
	cd_to_dir(data, target_dir, current_dir);
}

void	get_oldpwd(t_data *data, char **target_dir, int *valid)
{
	int		index;
	char	*equals;

	*valid = 0;
	index = find_env_var(data->env, "OLDPWD");
	if (index != -1 && data->env[index])
	{
		equals = ft_strchr(data->env[index], '=');
		if (equals && *(equals + 1))
		{
			*target_dir = equals + 1;
			ft_printf("%s\n", *target_dir);
			*valid = 1;
		}
		else
			ft_printf("cd: OLDPWD not set properly\n");
	}
	else
		ft_printf("cd: OLDPWD not set\n");
}

void	cd_to_oldpwd(t_data *data, char current_dir[1024])
{
	char	*target_dir;
	int		valid;

	get_oldpwd(data, &target_dir, &valid);
	if (valid)
		cd_to_dir(data, target_dir, current_dir);
}
