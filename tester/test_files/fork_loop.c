/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fork_loop.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/09 11:11:32 by lrussier          #+#    #+#             */
/*   Updated: 2026/05/06 13:17:03 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

// more info here: https://claude.ai/chat/5caf92c5-cd17-4465-a3fa-c0aa198084e6

// À quoi sert le fork dans ce code
// Pas à tester les fd leaks directement. Les vraies raisons :
// 1. Tester la gestion des signaux
// Avec deux process qui tournent, tu vérifies que Ctrl+C tue bien tout le foreground process group, pas juste un. Ton minishell doit setup le bon process group avec setpgid().
// 2. Tester le waiting / zombies
// Si ton minishell ne wait() pas correctement tous ses descendants, tu chopes des zombies. Vérifiable avec ps aux | grep Z.
// 3. Tester la persistance des leaks à travers fork
// Le child d'un fork() hérite aussi des fds. Donc si le minishell leak, le leak est dans le child, et dans son sous-child après fork. Tu peux le vérifier en regardant les /proc/PID/fd/ des deux process.
// 4. Stress-test du parsing
// Un programme qui boucle longtemps t'oblige à gérer le cas "process actif" plutôt que "process qui termine immédiatement", ce qui révèle des bugs de wait/blocking.
// TL;DR
// Le open() dans ton C est un symptôme à observer, pas un test en soi. Le fork() sert à tester signaux/zombies/process groups, pas les fd leaks. Pour les leaks, l'outil c'est /proc/PID/fd/ ou lsof -p PID.


// Tester leak
//
// terminal 1:
// ./fork_loop
//
// terminal 2:
// pgrep -a fork_loop
// ls -ls /proc/<PID>/fd/
//
// expected:
// 0 -> /dev/pts/X
// 1 -> /dev/pts/X
// 2 -> /dev/pts/X
// 3 -> /chemin/vers/infile
//
// suspicious
// 0 -> /dev/pts/X
// 1 -> /dev/pts/X
// 2 -> /dev/pts/X
// 3 -> /tmp/heredoc_random   <-- WTF
// 4 -> pipe:[12345]          <-- WTF
// 5 -> /chemin/vers/infile

int	main(int argc, char **argv)
{
	int	pid;

	(void)argc;
	(void)argv;
	pid = fork();
	open("infile", O_RDONLY);
	while (1)
	{
		if (pid == 0)
			printf("\033[33mHello from child (pid =%i)\033[m\n", pid);
		else
			printf("\033[34mHello from parent (pid =%i)\033[m\n", pid);
		sleep(1);
	}
}
