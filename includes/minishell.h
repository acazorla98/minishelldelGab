/* ************************************************************************** */
/*																			  */
/*														  :::	   ::::::::	  */
/*	 minishell.h										:+:		 :+:	:+:	  */
/*													  +:+ +:+		  +:+	  */
/*	 By: fragamez <fragamez@student.42malaga.com	+#+	 +:+	   +#+		  */
/*												  +#+#+#+#+#+	+#+			  */
/*	 Created: 2025/11/07 11:50:38 by fragamez		   #+#	  #+#			  */
/*	 Updated: 2025/11/07 13:02:18 by fragamez		  ###	########.fr		  */
/*																			  */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <string.h>
# include <errno.h>
# include <signal.h>
# include <sys/wait.h>
# include <sys/types.h>
# include <sys/stat.h>
# include <fcntl.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <ctype.h>

# define PIPE_READ 0
# define PIPE_WRITE 1

typedef struct s_env
{
	char			*key;
	char			*value;
	struct s_env	*next;
}	t_env;

typedef struct s_cmd
{
	char			**args;	// Argumentos del comando
	char			*input_file; // Archivo de entrada (<)
	char			*output_file;// Archivo de salida (>)
	char			*append_file;// Archivo de salida en modo append (>>)
	char			*stderr_file; // Archivo para stderr (2>)
	char			*stderr_append_file; // Archivo para stderr append (2>>)
	int				redirect_stderr_to_stdout; // Flag para 2>&1
	int				pipe_out;	// Flag para pipe de salida
	int				has_pipe;	// Flag para indicar si hay pipe
	struct s_cmd	*next;	// Siguiente comando en caso de pipe
}	t_cmd;

typedef struct s_shell
{
	t_env	*env;	// Lista enlazada de variables de entorno
	t_cmd	*cmd;	// Comando actual
	int		last_status;	// Estado de salida del último comando
	int		running;	// Flag para controlar el bucle principal
}	t_shell;

// Funciones de inicialización
t_shell		*init_shell(char **envp);
void		init_signals(void);

// Funciones de parsing
t_cmd		*parse_line(char *line);
char		**split_args(char *str);
char		*expand_variables(char *str, t_shell *shell);

// Funciones de ejecución
int			execute_cmd(t_shell *shell);
int			execute_builtin(t_shell *shell);
int			execute_external(t_shell *shell);

// Built-ins
int			ft_echo(char **args);
int			ft_cd(char **args, t_shell *shell);
int			ft_pwd(void);
int			ft_export(char **args, t_shell *shell);
int			ft_unset(char **args, t_shell *shell);
int			ft_env(t_shell *shell);
int			ft_exit(char **args, t_shell *shell);
int			ft_clear(void);
int			ft_history(void);

// Funciones de utilidad
char		*find_path(char *cmd, t_shell *shell);
t_env		*get_env_value(t_shell *shell, char *key);
void		add_env(t_shell *shell, char *key, char *value);
void		remove_env(t_shell *shell, char *key);

// Small I/O helpers (libft-like)
void		ft_putstr_fd(char *s, int fd);
void		ft_putendl_fd(char *s, int fd);

// Funciones de limpieza
void		free_cmd(t_cmd *cmd);
void		free_env(t_env *env);
void		free_shell(t_shell *shell);

// Populate environment from envp
void		populate_env(t_shell *shell, char **envp);

// Process helpers
int			spawn_and_wait(char *path, char **args);

#endif