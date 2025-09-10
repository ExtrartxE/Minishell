/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 10:50:51 by paboute           #+#    #+#             */
/*   Updated: 2025/04/30 13:57:55 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_in_quotes(const char *str, const char *pos)
{
	int			in_single;
	int			in_double;
	const char	*ptr;

	in_single = 0;
	in_double = 0;
	ptr = str;
	while (ptr < pos)
	{
		if (*ptr == '\'' && !in_double && (ptr == str || *(ptr - 1) != '\\'))
			in_single = !in_single;
		else if (*ptr == '"' && !in_single && (ptr == str || *(ptr
					- 1) != '\\'))
			in_double = !in_double;
		ptr++;
	}
	if (in_single)
		return (1);
	if (in_double)
		return (2);
	return (0);
}

char	*handle_env_var_expansion(const char *input, char **env, int i)
{
	char	*var_name;
	char	*var_value;
	int		len;
	int		j;

	j = i + 1;
	while (input[j] && (ft_isalnum(input[j]) || input[j] == '_'))
		j++;
	len = j - (i + 1);
	if (len <= 0)
		return (ft_strdup("$"));
	var_name = ft_substr(input, i + 1, len);
	if (!var_name)
		return (NULL);
	var_value = get_env_value(var_name, env);
	free(var_name);
	return (var_value);
}

int	get_end_index(const char *str, int i)
{
	int	j;

	j = i + 1;
	while (str[j] && (ft_isalnum(str[j]) || str[j] == '_'))
		j++;
	return (j);
}
