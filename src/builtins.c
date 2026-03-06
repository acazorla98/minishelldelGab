/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fragamez <fragamez@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 12:25:46 by fragamez          #+#    #+#             */
/*   Updated: 2025/12/16 15:10:09 by fragamez         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static void	print_echo_string(const char *str, int interpret_escapes)
{
	int	i;

	i = 0;
	if (!interpret_escapes)
	{
		printf("%s", str);
		return ;
	}
	while (str[i])
	{
		if (str[i] == '\\' && str[i + 1])
		{
			i++;
			if (str[i] == 'n')
				printf("\n");
			else if (str[i] == 't')
				printf("\t");
			else if (str[i] == 'r')
				printf("\r");
			else if (str[i] == '\\')
				printf("\\");
			else
				printf("\\%c", str[i]);
		}
		else
			printf("%c", str[i]);
		i++;
	}
}

int	ft_echo(char **args)
{
	int	i;
	int	n_flag;
	int	e_flag;

	n_flag = 0;
	e_flag = 0;
	i = 1;
	while (args[i] && (strcmp(args[i], "-n") == 0 || strcmp(args[i], "-e") == 0))
	{
		if (strcmp(args[i], "-n") == 0)
			n_flag = 1;
		else if (strcmp(args[i], "-e") == 0)
			e_flag = 1;
		i++;
	}
	while (args[i])
	{
		print_echo_string(args[i], e_flag);
		if (args[i + 1])
			printf(" ");
		i++;
	}
	if (!n_flag)
		printf("\n");
	return (0);
}

int	ft_pwd(void)
{
	char	current[4096];

	if (getcwd(current, sizeof(current)))
	{
		printf("%s\n", current);
		return (0);
	}
	perror("pwd");
	return (1);
}

int	ft_env(t_shell *shell)
{
	t_env	*current;

	current = shell->env;
	while (current)
	{
		printf("%s=%s\n", current->key, current->value);
		current = current->next;
	}
	return (0);
}

int	ft_exit(char **args, t_shell *shell)
{
	int	status;

	if (args[1])
	{
		status = atoi(args[1]);
		shell->running = 0;
		return (status);
	}
	shell->running = 0;
	return (shell->last_status);
}

int	ft_clear(void)
{
	printf("\033[2J\033[H");
	return (0);
}

int	ft_history(void)
{
	printf("history not yet implemented\n");
	return (0);
}
