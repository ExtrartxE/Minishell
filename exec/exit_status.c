/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_status.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 18:14:04 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/30 11:37:33 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	count_exit_status_occurrences(const char *input)
{
	size_t	i;
	int		count;

	count = 0;
	i = 0;
	while (i < ft_strlen(input))
	{
		if (input[i] == '$' && input[i + 1] == '?')
		{
			count++;
			i += 2;
		}
		else
			i++;
	}
	return (count);
}

static char	*allocate_result_string(const char *input, size_t exit_str_len,
		int count)
{
	size_t	input_len;
	char	*result;

	input_len = ft_strlen(input);
	result = malloc(input_len + (count * (exit_str_len - 2)) + 1);
	if (!result)
		return (NULL);
	return (result);
}

void	process_exit_status(const char *input, char *result,
		const char *exit_str, size_t *j)
{
	size_t	i;
	size_t	exit_str_len;

	i = 0;
	exit_str_len = ft_strlen(exit_str);
	while (input[i])
	{
		if (input[i] == '$' && input[i + 1] == '?')
		{
			ft_memcpy(&result[*j], exit_str, exit_str_len);
			*j += exit_str_len;
			i += 2;
		}
		else
		{
			result[*j] = input[i];
			(*j)++;
			i++;
		}
	}
	result[*j] = '\0';
}

char	*replace_exit_status(const char *input)
{
	char	*result;
	char	*exit_str;
	size_t	exit_str_len;
	int		count;
	size_t	j;

	if (!input)
		return (NULL);
	count = count_exit_status_occurrences(input);
	if (count == 0)
		return (ft_strdup(input));
	exit_str = ft_itoa(g_exit_status);
	if (!exit_str)
		return (ft_strdup(input));
	exit_str_len = ft_strlen(exit_str);
	result = allocate_result_string(input, exit_str_len, count);
	if (!result)
	{
		free(exit_str);
		return (ft_strdup(input));
	}
	j = 0;
	process_exit_status(input, result, exit_str, &j);
	free(exit_str);
	return (result);
}

char	*expand_variables(char *input)
{
	char	*expanded;

	expanded = replace_exit_status(input);
	if (!expanded)
		return (NULL);
	return (expanded);
}
