/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_cd.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fragamez <fragamez@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 12:25:56 by fragamez          #+#    #+#             */
/*   Updated: 2025/12/09 12:25:59 by fragamez         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static void	update_pwd_vars(t_shell *shell, char *current)
{
	char	*old_pwd;

	old_pwd = getenv("PWD");
	if (old_pwd)
		add_env(shell, "OLDPWD", old_pwd);
	add_env(shell, "PWD", current);
}

int	ft_cd(char **args, t_shell *shell)
{
	char	*path;
	char	current[4096];
	t_env	*home_env;

	if (!args[1])
	{
		home_env = get_env_value(shell, "HOME");
		if (!home_env || !home_env->value)
		{
			ft_putstr_fd("cd: HOME not set\n", 2);
			return (1);
		}
		path = home_env->value;
	}
	else
		path = args[1];
	if (chdir(path) != 0)
	{
		perror("cd");
		return (1);
	}
	if (getcwd(current, sizeof(current)))
		update_pwd_vars(shell, current);
	return (0);
}

int	ft_export(char **args, t_shell *shell)
{
	int		i;
	char	*equal_sign;
	char	*key;
	char	*value;

	if (!args[1])
		return (ft_env(shell));
	i = 1;
	while (args[i])
	{
		equal_sign = strchr(args[i], '=');
		if (equal_sign)
		{
			*equal_sign = '\0';
			key = args[i];
			value = equal_sign + 1;
			add_env(shell, key, value);
			*equal_sign = '=';
		}
		i++;
	}
	return (0);
}

int	ft_unset(char **args, t_shell *shell)
{
	int	i;

	i = 1;
	while (args[i])
	{
		remove_env(shell, args[i]);
		i++;
	}
	return (0);
}
