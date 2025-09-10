/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export_exec.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 17:51:49 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/28 17:42:02 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*create_new_appended_value(char *current_value, char *value)
{
	char	*new_value;
	size_t	len_current;
	size_t	len_value;

	len_current = ft_strlen(current_value);
	len_value = ft_strlen(value);
	new_value = malloc(len_current + len_value + 1);
	if (!new_value)
		return (NULL);
	ft_strlcpy(new_value, current_value, len_current + 1);
	ft_strlcat(new_value, value, len_current + len_value + 1);
	return (new_value);
}

void	handle_existing_value(t_data *data, char *key, char *current_value,
		char *value)
{
	char	*new_value;

	current_value++;
	new_value = create_new_appended_value(current_value, value);
	if (!new_value)
		return ;
	free_and_set_env(data, key, new_value);
}

void	process_append_value(t_data *data, char *key, char *value)
{
	int		index;
	char	*current_value;

	index = find_env_var(data->env, key);
	if (index != -1)
	{
		current_value = ft_strchr(data->env[index], '=');
		if (current_value)
			handle_existing_value(data, key, current_value, value);
		else
			set_env_var_with_equals(data, key, value, 1);
	}
	else
		set_env_var_with_equals(data, key, value, 1);
}

void	handle_export_append(t_data *data, char *key, char *key_end, char tmp)
{
	char	*value;
	char	*current_value;

	(void)tmp;
	*key_end = '\0';
	value = ft_strdup(key_end + 2);
	if (!value)
		return ;
	value = expand_value_if_needed(value, data);
	current_value = get_env_value(key, data->env);
	process_append_value(data, key, value);
	free(value);
	if (current_value)
		free(current_value);
}

void	handle_export_equals(t_data *data, char *key, char *key_end, char tmp)
{
	char	*value;
	int		index;

	(void)tmp;
	*key_end = '\0';
	value = ft_strdup(key_end + 1);
	if (!value)
		return ;
	value = expand_value_if_needed(value, data);
	index = find_env_var(data->env, key);
	if (index != -1)
		set_env_var(data, key, value);
	else
		set_env_var_with_equals(data, key, value, 1);
	free(value);
}
