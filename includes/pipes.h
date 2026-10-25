#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

static void sonner(int fd);
static void attendre(int fd);
static void ecrire_paire(int fd, const char *p);
static void fils_1(int fd_data, int fd_sonner_2, int fd_attendre_2);