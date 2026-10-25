#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stddef.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <errno.h>

typedef struct {
    int id;
    char dest;
    float poids;
} Colis;

typedef struct {
    char zone;
    size_t nbColis;
    float poidsTotal;
} Zone;

typedef struct {
    int id;
    char dest;
    float poids;
} Colis;

typedef struct {
    char zone;
    size_t nbColis;
    float poidsTotal;
} Zone;

static void sonner(int fd);
static void attendre(int fd);
static void ecrire_paire(int fd, const char *p);
static void fils_1(int fd_data, int fd_sonner_2, int fd_attendre_2);