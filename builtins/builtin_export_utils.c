/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export_utils.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 17:51:05 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/28 15:34:18 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_sorted_env(char **sorted_env, int env_size)
{
	int	i;

	i = 0;
	while (i < env_size)
	{
		free(sorted_env[i]);
		i++;
	}
	free(sorted_env);
}

int	is_valid_identifier(char *key)
{
	int	j;

	if (!((key[0] >= 'a' && key[0] <= 'z') || (key[0] >= 'A' && key[0] <= 'Z')
			|| key[0] == '_'))
		return (0);
	j = 1;
	while (key[j] && key[j] != '=' && key[j] != '+')
	{
		if (!((key[j] >= 'a' && key[j] <= 'z') || (key[j] >= 'A'
					&& key[j] <= 'Z') || (key[j] >= '0' && key[j] <= '9')
				|| key[j] == '_'))
			return (0);
		j++;
	}
	return (1);
}

void	print_invalid_identifier(char *key)
{
	ft_printf("minishell: export: `%s': not a valid identifier\n", key);
	g_exit_status = 1;
}

char	*find_key_end(char *key)
{
	char	*key_end;

	key_end = key;
	while (*key_end && *key_end != '=' && *key_end != '+')
		key_end++;
	return (key_end);
}

int	check_append_mode(char *key_end)
{
	if (*key_end == '+' && *(key_end + 1) == '=')
		return (1);
	return (0);
}
