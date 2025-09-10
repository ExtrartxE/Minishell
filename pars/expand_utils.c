/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/10 11:49:30 by paboute           #+#    #+#             */
/*   Updated: 2025/04/25 16:10:31 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*join_prefix_suffix(char *prefix, char *replacement, char *suffix)
{
	char	*tmp;
	char	*result;

	tmp = ft_strjoin(prefix, replacement);
	free(prefix);
	if (!tmp)
	{
		free(suffix);
		return (NULL);
	}
	result = ft_strjoin(tmp, suffix);
	free(tmp);
	free(suffix);
	return (result);
}

char	*replace_substr(const char *src, int start,
			int end, const char *replacement)
{
	char	*prefix;
	char	*suffix;

	if (!src || !replacement || start < 0 || end < start)
		return (NULL);
	if (end > (int)ft_strlen(src))
		return (NULL);
	prefix = ft_substr(src, 0, start);
	if (!prefix)
		return (NULL);
	suffix = ft_strdup(src + end);
	if (!suffix)
	{
		free(prefix);
		return (NULL);
	}
	return (join_prefix_suffix(prefix, (char *)replacement, suffix));
}

char	*get_env_value(char *var, char **env)
{
	int		i;
	int		len;
	char	*env_var;

	if (!var || !env)
		return (NULL);
	len = ft_strlen(var);
	i = 0;
	while (env[i])
	{
		if (ft_strncmp(env[i], var, len) == 0 && env[i][len] == '=')
		{
			env_var = ft_strdup(env[i] + len + 1);
			if (!env_var)
				return (NULL);
			return (env_var);
		}
		i++;
	}
	env_var = ft_strdup("");
	if (!env_var)
		return (NULL);
	return (env_var);
}
