/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fragamez <fragamez@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 12:23:52 by fragamez          #+#    #+#             */
/*   Updated: 2025/12/16 15:14:20 by fragamez         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../includes/minishell.h"

static char	*remove_quotes(char *arg)
{
	char	*result;
	int		i;
	int		j;
	int		len;

	if (!arg)
		return (NULL);
	len = strlen(arg);
	result = malloc(len + 1);
	if (!result)
		return (arg);
	i = 0;
	j = 0;
	while (arg[i])
	{
		if (arg[i] != '"' && arg[i] != '\'')
		{
			result[j] = arg[i];
			j++;
		}
		i++;
	}
	result[j] = '\0';
	free(arg);
	return (result);
}

static char	*get_next_arg(char *str, int *i)
{
	char	*arg;
	int		start;
	int		len;
	int		in_quote;

	while (str[*i] && str[*i] == ' ')
		(*i)++;
	start = *i;
	len = 0;
	in_quote = 0;
	while (str[*i])
	{
		if (str[*i] == '"')
			in_quote = !in_quote;
		if (!in_quote && (str[*i] == ' ' || str[*i] == '<' || str[*i] == '>'))
			break ;
		(*i)++;
		len++;
	}
	if (len == 0)
		return (NULL);
	arg = malloc(sizeof(char) * (len + 1));
	if (!arg)
		return (NULL);
	strncpy(arg, str + start, len);
	arg[len] = '\0';
	return (remove_quotes(arg));
}

char	**split_args(char *str)
{
	char	**args;
	int		count;
	int		i;
	int		j;
	char	*arg;

	if (!str || !*str)
		return (NULL);
	count = 0;
	i = 0;
	while (str[i])
	{
		while (str[i] && str[i] == ' ')
			i++;
		if (!str[i] || str[i] == '<' || (str[i] == '>' && str[i + 1] != '>') || (str[i] == '>' && str[i + 1] == '>'))
			break ;
		arg = get_next_arg(str, &i);
		if (arg)
		{
			count++;
			free(arg);
		}
		if (!str[i] || str[i] == '<' || str[i] == '>')
			break ;
	}
	args = malloc(sizeof(char *) * (count + 1));
	if (!args)
		return (NULL);
	i = 0;
	j = 0;
	while (j < count)
	{
		args[j] = get_next_arg(str, &i);
		if (!args[j])
		{
			while (j > 0)
				free(args[--j]);
			free(args);
			return (NULL);
		}
		j++;
	}
	args[j] = NULL;
	return (args);
}

char	*expand_variables(char *str, t_shell *shell)
{
	char	*result;
	char	*temp;
	int		i;
	int		j;
	char	var_name[256];
	char	var_value[4096];
	t_env	*env_node;
	int		len;
	int		in_single_quote;
	int		in_double_quote;

	result = malloc(4096);
	if (!result)
		return (strdup(str));
	i = 0;
	j = 0;
	in_single_quote = 0;
	in_double_quote = 0;
	while (str[i] && j < 4095)
	{
		if (str[i] == '\'' && !in_double_quote)
		{
			in_single_quote = !in_single_quote;
			result[j++] = str[i++];
		}
		else if (str[i] == '"' && !in_single_quote)
		{
			in_double_quote = !in_double_quote;
			result[j++] = str[i++];
		}
		else if (str[i] == '$' && !in_single_quote)
		{
			i++;
			if (str[i] == '?')
			{
				len = snprintf(var_value, sizeof(var_value), "%d", 
					shell->last_status);
				strncpy(result + j, var_value, len);
				j += len;
				i++;
			}
			else if (str[i] == '$')
			{
				result[j++] = '$';
				i++;
			}
			else
			{
				temp = var_name;
				while (str[i] && (isalnum(str[i]) || str[i] == '_'))
					*temp++ = str[i++];
				*temp = '\0';
				if (var_name[0])
				{
					env_node = get_env_value(shell, var_name);
					if (env_node && env_node->value)
					{
						len = strlen(env_node->value);
						strncpy(result + j, env_node->value, len);
						j += len;
					}
				}
			}
		}
		else
		{
			result[j++] = str[i++];
		}
	}
	result[j] = '\0';
	return (result);
}

static t_cmd	*create_cmd_node(void)
{
	t_cmd	*cmd;

	cmd = malloc(sizeof(t_cmd));
	if (!cmd)
		return (NULL);
	cmd->args = NULL;
	cmd->input_file = NULL;
	cmd->output_file = NULL;
	cmd->append_file = NULL;
	cmd->stderr_file = NULL;
	cmd->stderr_append_file = NULL;
	cmd->redirect_stderr_to_stdout = 0;
	cmd->pipe_out = 0;
	cmd->has_pipe = 0;
	cmd->next = NULL;
	return (cmd);
}

static void	handle_redirections(t_cmd *cmd, char **args)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (args[i])
	{
		if (!strcmp(args[i], "<"))
		{
			if (args[i + 1])
			{
				cmd->input_file = strdup(args[i + 1]);
				i += 2;
			}
			else
				i++;
		}
		else if (!strcmp(args[i], ">>"))
		{
			if (args[i + 1])
			{
				cmd->append_file = strdup(args[i + 1]);
				i += 2;
			}
			else
				i++;
		}
		else if (!strcmp(args[i], ">"))
		{
			if (args[i + 1])
			{
				cmd->output_file = strdup(args[i + 1]);
				i += 2;
			}
			else
				i++;
		}
		else if (!strcmp(args[i], "2>>"))
		{
			if (args[i + 1])
			{
				cmd->stderr_append_file = strdup(args[i + 1]);
				i += 2;
			}
			else
				i++;
		}
		else if (!strcmp(args[i], "2>"))
		{
			if (args[i + 1])
			{
				if (!strcmp(args[i + 1], "&1"))
				{
					cmd->redirect_stderr_to_stdout = 1;
					i += 2;
				}
				else
				{
					cmd->stderr_file = strdup(args[i + 1]);
					i += 2;
				}
			}
			else
				i++;
		}
		else
		{
			args[j] = args[i];
			j++;
			i++;
		}
	}
	args[j] = NULL;
}

static char	**parse_segment_with_redirects(char *segment)
{
	char	**result;
	int		count;
	int		i;
	int		j;

	count = 0;
	i = 0;
	while (segment[i])
	{
		while (segment[i] && segment[i] == ' ')
			i++;
		if (!segment[i])
			break ;
		if (segment[i] == '<')
		{
			count++;
			i++;
			while (segment[i] && segment[i] == ' ')
				i++;
			while (segment[i] && segment[i] != ' ')
				i++;
			count++;
		}
		else if (segment[i] == '>')
		{
			if (segment[i + 1] == '>')
			{
				count++;
				i += 2;
				while (segment[i] && segment[i] == ' ')
					i++;
				while (segment[i] && segment[i] != ' ')
					i++;
				count++;
			}
			else
			{
				count++;
				i++;
				while (segment[i] && segment[i] == ' ')
					i++;
				while (segment[i] && segment[i] != ' ')
					i++;
				count++;
			}
		}
		else
		{
			while (segment[i] && segment[i] != ' ' && segment[i] != '<' && segment[i] != '>')
				i++;
			count++;
		}
	}
	result = malloc(sizeof(char *) * (count + 1));
	if (!result)
		return (NULL);
	i = 0;
	j = 0;
	while (segment[i] && j < count)
	{
		while (segment[i] && segment[i] == ' ')
			i++;
		if (!segment[i])
			break ;
		if (segment[i] == '<')
		{
			result[j] = strdup("<");
			j++;
			i++;
			while (segment[i] && segment[i] == ' ')
				i++;
			int start = i;
			while (segment[i] && segment[i] != ' ')
				i++;
			result[j] = malloc(i - start + 1);
			strncpy(result[j], segment + start, i - start);
			result[j][i - start] = '\0';
			j++;
		}
		else if (segment[i] == '>' && segment[i + 1] == '>')
		{
			result[j] = strdup(">>");
			j++;
			i += 2;
			while (segment[i] && segment[i] == ' ')
				i++;
			int start = i;
			while (segment[i] && segment[i] != ' ')
				i++;
			result[j] = malloc(i - start + 1);
			strncpy(result[j], segment + start, i - start);
			result[j][i - start] = '\0';
			j++;
		}
		else if (segment[i] == '>')
		{
			result[j] = strdup(">");
			j++;
			i++;
			while (segment[i] && segment[i] == ' ')
				i++;
			int start = i;
			while (segment[i] && segment[i] != ' ')
				i++;
			result[j] = malloc(i - start + 1);
			strncpy(result[j], segment + start, i - start);
			result[j][i - start] = '\0';
			j++;
		}
		else
		{
			int start = i;
			while (segment[i] && segment[i] != ' ' && segment[i] != '<' && segment[i] != '>')
				i++;
			result[j] = malloc(i - start + 1);
			strncpy(result[j], segment + start, i - start);
			result[j][i - start] = '\0';
			result[j] = remove_quotes(result[j]);
			j++;
		}
	}
	result[j] = NULL;
	return (result);
}

static t_cmd	*parse_pipe_segment(char *line, int *pos)
{
	t_cmd	*cmd;
	char	**args;
	char	*segment;
	int		start;
	int		end;
	int		len;

	while (line[*pos] && line[*pos] == ' ')
		(*pos)++;
	start = *pos;
	end = start;
	while (line[end] && line[end] != '|')
		end++;
	if (line[end] == '|')
	{
		*pos = end + 1;
	}
	else
	{
		*pos = end;
	}
	len = end - start;
	while (len > 0 && line[start + len - 1] == ' ')
		len--;
	if (len == 0)
		return (NULL);
	segment = malloc(len + 1);
	if (!segment)
		return (NULL);
	strncpy(segment, line + start, len);
	segment[len] = '\0';
	cmd = create_cmd_node();
	if (!cmd)
	{
		free(segment);
		return (NULL);
	}
	args = parse_segment_with_redirects(segment);
	free(segment);
	if (!args)
	{
		free(cmd);
		return (NULL);
	}
	cmd->args = args;
	handle_redirections(cmd, cmd->args);
	return (cmd);
}

t_cmd	*parse_line(char *line)
{
	t_cmd	*cmd;
	t_cmd	*head;
	t_cmd	*current;
	int		pos;
	int		cmd_count;

	if (!line || !*line)
		return (NULL);
	head = NULL;
	current = NULL;
	pos = 0;
	cmd_count = 0;
	while (line[pos])
	{
		while (line[pos] && line[pos] == ' ')
			pos++;
		if (!line[pos])
			break ;
		cmd = parse_pipe_segment(line, &pos);
		if (!cmd)
			continue ;
		if (!head)
			head = cmd;
		else
			current->next = cmd;
		current = cmd;
		cmd_count++;
	}
	if (head && cmd_count > 1)
		head->has_pipe = 1;
	return (head);
}
