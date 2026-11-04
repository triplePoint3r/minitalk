/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zshkukan <zshkukan@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/20 17:28:48 by zshkukan          #+#    #+#             */
/*   Updated: 2025/12/22 16:54:04 by zshkukan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk_bonus.h"

static void	msg_handler(unsigned char byte_char, pid_t client)
{
	static unsigned char	*msg = NULL;
	static int				index = 0;
	unsigned char			*new_char_onmsg;

	if (msg == NULL)
		msg = ft_calloc(1, 1);
	if (byte_char != '\0')
	{
		new_char_onmsg = ft_calloc(index + 2, 1);
		ft_memcpy(new_char_onmsg, msg, index);
		new_char_onmsg[index] = byte_char;
		free(msg);
		msg = new_char_onmsg;
		index++;
	}
	else
	{
		ft_printf("%s\n", msg);
		free(msg);
		msg = NULL;
		index = 0;
		kill(client, SIGUSR1);
	}
}

static void	handler(int sig, siginfo_t *info, void *context)
{
	static unsigned char		byte_char = 0;
	static int					index_bits = 0;

	(void)context;
	byte_char = (byte_char << 1) | (sig == SIGUSR1);
	index_bits++;
	if (index_bits == 8)
	{
		msg_handler(byte_char, info->si_pid);
		byte_char = 0;
		index_bits = 0;
	}
	kill(info->si_pid, SIGUSR2);
}

int	main(void)
{
	struct sigaction	sa;

	sa.sa_sigaction = handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_SIGINFO;
	sigaction(SIGUSR1, &sa, NULL);
	sigaction(SIGUSR2, &sa, NULL);
	ft_printf("Server PID: %d\n", getpid());
	while (1)
		pause();
}
