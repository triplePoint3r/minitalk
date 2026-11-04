/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zshkukan <zshkukan@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/20 17:28:39 by zshkukan          #+#    #+#             */
/*   Updated: 2025/12/22 16:54:20 by zshkukan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk_bonus.h"

int	g_ack_bit = 1;

static void	ack_bits(int sig)
{
	if (sig == SIGUSR2)
		g_ack_bit = 0;
	if (sig == SIGUSR1)
		exit(0);
}

static void	send_msg(char *msg, pid_t server_pid)
{
	int	bit;

	while (1)
	{
		bit = 7;
		while (bit >= 0)
		{
			g_ack_bit = 1;
			if ((*msg >> bit) & 1)
				kill(server_pid, SIGUSR1);
			else
				kill(server_pid, SIGUSR2);
			while (g_ack_bit)
				usleep(1);
			bit--;
		}
		msg++;
	}
}

int	main(int ac, char **av)
{
	pid_t				server_pid;
	struct sigaction	sa;

	sa.sa_handler = ack_bits;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sigaction(SIGUSR2, &sa, NULL);
	sigaction(SIGUSR1, &sa, NULL);
	if (ac != 3)
		return (1);
	if (ft_atoi(av[1]) == 0 || ft_atoi(av[1]) < 0)
		return (1);
	if (av[2][0] == '\0')
		return (1);
	server_pid = ft_atoi(av[1]);
	send_msg(av[2], server_pid);
	return (0);
}
