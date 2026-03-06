/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fragamez <fragamez@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 12:24:07 by fragamez          #+#    #+#             */
/*   Updated: 2025/12/09 12:24:10 by fragamez         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../includes/minishell.h"

static void	handle_line(t_shell *shell, char *line)
{
	char	*expanded_line;

	if (*line)
	{
		add_history(line);
		expanded_line = expand_variables(line, shell);
		shell->cmd = parse_line(expanded_line);
		if (shell->cmd)
		{
			shell->last_status = execute_cmd(shell);
			free_cmd(shell->cmd);
			shell->cmd = NULL;
		}
		free(expanded_line);
	}
}

static void	shell_loop(t_shell *shell)
{
	char	*line;

	while (shell->running)
	{
		line = readline("minishell> ");
		if (!line)
			break ;
		handle_line(shell, line);
		free(line);
	}
}

int	main(int argc, char **argv, char **envp)
{
	t_shell	*shell;

	(void)argc;
	(void)argv;
	shell = init_shell(envp);
	if (!shell)
		return (1);
	init_signals();
	shell_loop(shell);
	free_shell(shell);
	return (0);
}
