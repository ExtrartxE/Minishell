/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_status2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 13:31:34 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/30 13:53:29 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	should_expand_env_var(const char *input, int index)
{
	int	in_quotes;

	if (input[index] != '$')
		return (0);
	in_quotes = is_in_quotes(input, &input[index]);
	if (in_quotes == 1)
		return (0);
	return (1);
}

static void	expand_env_var(char **result, const char *input, char **env, int *i)
{
	char	*expanded;
	char	*tmp;
	int		end;
	size_t	expanded_len;

	expanded = handle_env_var_expansion(input, env, *i);
	if (!expanded)
	{
		free(*result);
		*result = NULL;
		return ;
	}
	end = get_end_index(input, *i);
	expanded_len = ft_strlen(expanded);
	tmp = replace_substr(*result, *i, end, expanded);
	free(*result);
	free(expanded);
	if (!tmp)
	{
		*result = NULL;
		return ;
	}
	*result = tmp;
	*i += expanded_len;
}

static void	process_env_var(char **result, const char *input, char **env,
		int *i)
{
	if (should_expand_env_var(input, *i))
	{
		expand_env_var(result, input, env, i);
		if (!*result)
			return ;
	}
	else
		(*i)++;
}

void	handle_env_prefix(char **result, const char *input, char **env, int *i)
{
	int	quote_type;

	quote_type = is_in_quotes(*result, *result + *i);
	if (quote_type == 1 || (*i > 0 && (*result)[*i - 1] == '\\'))
	{
		(*i)++;
		return ;
	}
	process_env_var(result, input, env, i);
}

char	*expand_env_variables(const char *input, char **env)
{
	char	*result;
	int		i;

	if (!input || !env)
		return (NULL);
	result = ft_strdup(input);
	if (!result)
		return (NULL);
	i = 0;
	while (result[i])
	{
		if (result[i] == '$' && result[i + 1] && result[i + 1] != '?')
		{
			handle_env_prefix(&result, input, env, &i);
			if (!result)
				return (NULL);
			continue ;
		}
		i++;
	}
	return (result);
}
