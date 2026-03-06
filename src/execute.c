/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fragamez <fragamez@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 12:25:36 by fragamez          #+#    #+#             */
/*   Updated: 2025/12/16 15:14:51 by fragamez         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static char	*make_full_path(const char *dir, const char *cmd)
{
	char	*full_path;
	size_t	len;

	len = strlen(dir) + strlen(cmd) + 2;
	full_path = malloc(len);
	if (!full_path)
		return (NULL);
	strcpy(full_path, dir);
	strcat(full_path, "/");
	strcat(full_path, cmd);
	return (full_path);
}

static char	*search_in_path(char *pathdup, char *cmd)
{
	char	*dir;
	char	*full_path;

	dir = strtok(pathdup, ":");
	while (dir)
	{
		full_path = make_full_path(dir, cmd);
		if (!full_path)
		{
			free(pathdup);
			return (NULL);
		}
		if (access(full_path, X_OK) == 0)
		{
			free(pathdup);
			return (full_path);
		}
		free(full_path);
		dir = strtok(NULL, ":");
	}
	free(pathdup);
	return (NULL);
}

char	*find_path(char *cmd, t_shell *shell)
{
	char	*path_env;
	char	*pathdup;
	t_env	*env_node;

	if (cmd[0] == '/' || cmd[0] == '.')
		return (strdup(cmd));
	env_node = get_env_value(shell, "PATH");
	if (!env_node || !env_node->value)
		return (NULL);
	path_env = env_node->value;
	pathdup = strdup(path_env);
	return (search_in_path(pathdup, cmd));
}

static int	apply_redirections(t_cmd *cmd)
{
	int	fd;

	if (cmd->input_file)
	{
		fd = open(cmd->input_file, O_RDONLY);
		if (fd < 0)
		{
			perror(cmd->input_file);
			return (1);
		}
		dup2(fd, STDIN_FILENO);
		close(fd);
	}
	if (cmd->output_file)
	{
		fd = open(cmd->output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		if (fd < 0)
		{
			perror(cmd->output_file);
			return (1);
		}
		dup2(fd, STDOUT_FILENO);
		close(fd);
	}
	if (cmd->append_file)
	{
		fd = open(cmd->append_file, O_WRONLY | O_CREAT | O_APPEND, 0644);
		if (fd < 0)
		{
			perror(cmd->append_file);
			return (1);
		}
		dup2(fd, STDOUT_FILENO);
		close(fd);
	}
	if (cmd->redirect_stderr_to_stdout)
	{
		dup2(STDOUT_FILENO, STDERR_FILENO);
	}
	if (cmd->stderr_file)
	{
		fd = open(cmd->stderr_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		if (fd < 0)
		{
			perror(cmd->stderr_file);
			return (1);
		}
		dup2(fd, STDERR_FILENO);
		close(fd);
	}
	if (cmd->stderr_append_file)
	{
		fd = open(cmd->stderr_append_file, O_WRONLY | O_CREAT | O_APPEND, 0644);
		if (fd < 0)
		{
			perror(cmd->stderr_append_file);
			return (1);
		}
		dup2(fd, STDERR_FILENO);
		close(fd);
	}
	return (0);
}

int	execute_external(t_shell *shell)
{
	pid_t	pid;
	int		status;
	char	*path;

	path = find_path(shell->cmd->args[0], shell);
	if (!path)
	{
		ft_putstr_fd("minishell: command not found: ", 2);
		ft_putendl_fd(shell->cmd->args[0], 2);
		return (127);
	}
	pid = fork();
	if (pid == 0)
	{
		if (apply_redirections(shell->cmd) != 0)
			exit(1);
		execv(path, shell->cmd->args);
		perror("execv");
		exit(127);
	}
	else if (pid < 0)
	{
		perror("fork");
		free(path);
		return (1);
	}
	waitpid(pid, &status, 0);
	free(path);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (1);
}

static int	execute_pipe_cmd_v2(t_shell *shell, t_cmd *cmd, int input_fd, int output_fd, int *pipes, int pipe_count)
{
	pid_t	pid;
	char	*path;
	char	**args;
	int		i;

	if (!cmd->args || !cmd->args[0])
		return (0);
	args = cmd->args;
	
	pid = fork();
	if (pid == 0)
	{
		// Close all pipes in child process
		for (i = 0; i < pipe_count * 2; i++)
		{
			if (pipes[i] != input_fd && pipes[i] != output_fd)
				close(pipes[i]);
		}
		if (cmd->input_file || cmd->output_file || cmd->append_file)
			apply_redirections(cmd);
		if (input_fd != 0)
			dup2(input_fd, STDIN_FILENO);
		if (output_fd != 1)
			dup2(output_fd, STDOUT_FILENO);
		if (!strcmp(args[0], "echo"))
			exit(ft_echo(args));
		if (!strcmp(args[0], "pwd"))
			exit(ft_pwd());
		if (!strcmp(args[0], "env"))
			exit(ft_env(shell));
		if (!strcmp(args[0], "clear"))
			exit(ft_clear());
		if (!strcmp(args[0], "history"))
			exit(ft_history());
		path = find_path(args[0], shell);
		if (!path)
		{
			ft_putstr_fd("minishell: command not found: ", 2);
			ft_putendl_fd(args[0], 2);
			exit(127);
		}
		execv(path, args);
		perror("execv");
		exit(127);
	}
	else if (pid < 0)
	{
		perror("fork");
		return (1);
	}
	return (0);
}

int	execute_cmd(t_shell *shell)
{
	char	**args;
	int		fd_in_backup;
	int		fd_out_backup;
	int		fd;

	if (!shell->cmd || !shell->cmd->args || !shell->cmd->args[0])
		return (0);
	args = shell->cmd->args;
	if (!shell->cmd->has_pipe)
	{
		fd_in_backup = dup(STDIN_FILENO);
		fd_out_backup = dup(STDOUT_FILENO);
		if (shell->cmd->input_file)
		{
			fd = open(shell->cmd->input_file, O_RDONLY);
			if (fd >= 0)
				dup2(fd, STDIN_FILENO);
		}
		if (shell->cmd->output_file)
		{
			fd = open(shell->cmd->output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
			if (fd >= 0)
				dup2(fd, STDOUT_FILENO);
		}
		if (shell->cmd->append_file)
		{
			fd = open(shell->cmd->append_file, O_WRONLY | O_CREAT | O_APPEND, 0644);
			if (fd >= 0)
				dup2(fd, STDOUT_FILENO);
		}
		if (!strcmp(args[0], "echo"))
		{
			ft_echo(args);
		}
		else if (!strcmp(args[0], "cd"))
		{
			ft_cd(args, shell);
		}
		else if (!strcmp(args[0], "pwd"))
		{
			ft_pwd();
		}
		else if (!strcmp(args[0], "export"))
		{
			ft_export(args, shell);
		}
		else if (!strcmp(args[0], "unset"))
		{
			ft_unset(args, shell);
		}
		else if (!strcmp(args[0], "env"))
		{
			ft_env(shell);
		}
		else if (!strcmp(args[0], "exit"))
		{
			return (ft_exit(args, shell));
		}
		else if (!strcmp(args[0], "clear"))
		{
			ft_clear();
		}
		else if (!strcmp(args[0], "history"))
		{
			ft_history();
		}
		else
		{
			execute_external(shell);
		}
		dup2(fd_in_backup, STDIN_FILENO);
		dup2(fd_out_backup, STDOUT_FILENO);
		close(fd_in_backup);
		close(fd_out_backup);
		return (0);
	}
	else
	{
		int		*pipes;
		int		i;
		t_cmd	*tmp;
		int		pipe_count;
		int		input_fd;
		int		output_fd;

		pipe_count = 0;
		tmp = shell->cmd;
		while (tmp->next)
		{
			pipe_count++;
			tmp = tmp->next;
		}
		pipes = malloc(sizeof(int) * pipe_count * 2);
		if (!pipes)
			return (1);
		i = 0;
		tmp = shell->cmd;
		while (tmp->next)
		{
			if (pipe(pipes + i * 2) < 0)
			{
				free(pipes);
				perror("pipe");
				return (1);
			}
			tmp = tmp->next;
			i++;
		}
		i = 0;
		tmp = shell->cmd;
		while (tmp)
		{
			if (i == 0)
				input_fd = 0;
			else
				input_fd = pipes[(i - 1) * 2];
			if (i < pipe_count)
				output_fd = pipes[i * 2 + 1];
			else
				output_fd = 1;
			execute_pipe_cmd_v2(shell, tmp, input_fd, output_fd, pipes, pipe_count);
			tmp = tmp->next;
			i++;
		}
		for (i = 0; i < pipe_count * 2; i++)
			close(pipes[i]);
		free(pipes);
		while (wait(NULL) > 0)
			;
		return (0);
	}
}
