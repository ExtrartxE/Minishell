/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export_exec2.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 12:29:49 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/28 17:42:05 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	process_arg_for_export(t_data *data, char *arg)
{
	char	*key;
	char	*key_end;
	int		append_mode;
	char	tmp;

	key = arg;
	if (!is_valid_identifier(key))
	{
		print_invalid_identifier(key);
		return ;
	}
	key_end = find_key_end(key);
	append_mode = check_append_mode(key_end);
	if ((*key_end == '=' || append_mode))
	{
		tmp = *key_end;
		*key_end = '\0';
		if (append_mode)
			handle_export_append(data, key, key_end, tmp);
		else
			handle_export_equals(data, key, key_end, tmp);
	}
	else if (find_env_var(data->env, key) == -1)
		set_env_var_with_equals(data, key, "", 0);
}

void	builtin_export(char **args, t_data *data)
{
	int	i;

	if (args[1] == NULL)
	{
		export_no_args(data);
		return ;
	}
	i = 1;
	while (args[i] != NULL)
	{
		process_arg_for_export(data, args[i]);
		i++;
	}
}

void	builtin_unset(char **args, t_data *data)
{
	int	i;

	i = 1;
	if (args[1] == NULL)
	{
		fprintf(stderr, "unset: too few arguments\n");
		return ;
	}
	while (args[i] != NULL)
	{
		unset_env_var(data, args[i]);
		i++;
	}
}

void	free_and_set_env(t_data *data, char *key, char *new_value)
{
	set_env_var_with_equals(data, key, new_value, 1);
	free(new_value);
}

char	*expand_value_if_needed(char *value, t_data *data)
{
	char	*expanded;

	if (ft_strchr(value, '$') && !is_in_single_quotes(value))
	{
		expanded = replace_exit_status(value);
		if (expanded)
		{
			free(value);
			value = expanded;
		}
		expanded = expand_env_variables(value, data->env);
		if (expanded)
		{
			free(value);
			value = expanded;
		}
	}
	return (value);
}
