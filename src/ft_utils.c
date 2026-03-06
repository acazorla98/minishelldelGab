/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fragamez <fragamez@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 12:24:56 by fragamez          #+#    #+#             */
/*   Updated: 2025/12/09 12:25:11 by fragamez         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	ft_putstr_fd(char *s, int fd)
{
	if (!s)
		return ;
	write(fd, s, strlen(s));
}

void	ft_putendl_fd(char *s, int fd)
{
	if (!s)
	{
		write(fd, "\n", 1);
		return ;
	}
	write(fd, s, strlen(s));
	write(fd, "\n", 1);
}
