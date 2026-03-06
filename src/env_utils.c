/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fragamez <fragamez@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 13:20:00 by fragamez          #+#    #+#             */
/*   Updated: 2025/12/04 15:54:35 by fragamez         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static void	free_env_node(t_env *node)
{
	if (!node)
		return ;
	free(node->key);
	free(node->value);
	free(node);
}

static t_env	*create_env_node(char *key, char *value)
{
	t_env	*new;

	new = malloc(sizeof(t_env));
	if (!new)
		return (NULL);
	new->key = strdup(key);
	new->value = strdup(value);
	new->next = NULL;
	return (new);
}

void	populate_env(t_shell *shell, char **envp)
{
	int		i;
	char	*env_copy;
	char	*equal_pos;
	char	*key;
	char	*value;

	i = 0;
	while (envp[i])
	{
		env_copy = strdup(envp[i]);
		if (env_copy)
		{
			equal_pos = strchr(env_copy, '=');
			if (equal_pos)
			{
				*equal_pos = '\0';
				key = env_copy;
				value = equal_pos + 1;
				add_env(shell, key, value);
			}
			free(env_copy);
		}
		i++;
	}
}

void	add_env(t_shell *shell, char *key, char *value)
{
	t_env	*new;
	t_env	*tmp;

	if (!shell || !key)
		return ;
	tmp = shell->env;
	while (tmp)
	{
		if (strcmp(tmp->key, key) == 0)
		{
			free(tmp->value);
			tmp->value = strdup(value);
			return ;
		}
		tmp = tmp->next;
	}
	new = create_env_node(key, value);
	if (!new)
		return ;
	new->next = shell->env;
	shell->env = new;
}

t_env	*get_env_value(t_shell *shell, char *key)
{
	t_env	*current;

	if (!shell || !key || !shell->env)
		return (NULL);
	current = shell->env;
	while (current)
	{
		if (strcmp(current->key, key) == 0)
			return (current);
		current = current->next;
	}
	return (NULL);
}

void	remove_env(t_shell *shell, char *key)
{
	t_env	*current;
	t_env	*prev;

	if (!shell || !key || !shell->env)
		return ;
	if (strcmp(shell->env->key, key) == 0)
	{
		current = shell->env;
		shell->env = shell->env->next;
		free_env_node(current);
		return ;
	}
	prev = shell->env;
	current = prev->next;
	while (current)
	{
		if (strcmp(current->key, key) == 0)
		{
			prev->next = current->next;
			free_env_node(current);
			return ;
		}
		prev = current;
		current = current->next;
	}
}
