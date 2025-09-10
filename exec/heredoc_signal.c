/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_signal.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:31:57 by ncapellu          #+#    #+#             */
/*   Updated: 2025/04/23 14:58:04 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	heredoc_sigint_handler(int sig)
{
	(void)sig;
	write(STDOUT_FILENO, "\n", 1);
	exit(130);
}

void	setup_heredoc_signals(void (**old_sigint)(int),
		void (**old_sigquit)(int))
{
	*old_sigint = signal(SIGINT, SIG_IGN);
	*old_sigquit = signal(SIGQUIT, SIG_IGN);
}

void	restore_heredoc_signals(void (*old_sigint)(int),
		void (*old_sigquit)(int))
{
	signal(SIGINT, old_sigint);
	signal(SIGQUIT, old_sigquit);
}

void	child_heredoc_signal_setup(void)
{
	signal(SIGINT, heredoc_sigint_handler);
	signal(SIGQUIT, SIG_IGN);
}

void	handle_heredoc_termios(struct termios *orig_term,
		struct termios *term)
{
	tcgetattr(STDIN_FILENO, orig_term);
	tcgetattr(STDIN_FILENO, term);
	term->c_lflag |= 0001000;
	tcsetattr(STDIN_FILENO, TCSANOW, term);
}
