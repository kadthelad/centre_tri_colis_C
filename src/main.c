#include "../includes/pipes.h"

int main(void) {
    if (mkfifo("../test", 0600) == -1 && errno != EEXIST) {
        perror("Erreur mkfifo");
        return EXIT_FAILURE;
    }

    char commande[64];

    printf("Ecrivez votre commande (COLIS, ETAT ou QUIT) : ");
    if (scanf("%63s", commande) != 1) {
        fprintf(stderr, "Erreur de saisie\n");
        return EXIT_FAILURE;
    }

    int fd = open("../test", O_WRONLY);
    if (fd == -1) {
        perror("Erreur open");
        return EXIT_FAILURE;
    }

    ssize_t n = write(fd, commande, strlen(commande) + 1);
    if (n == -1) {
        perror("Erreur write");
        close(fd);
        return EXIT_FAILURE;
    }

    close(fd);

    if (strcmp(commande, "QUIT") == 0) {
        printf("Arrêt de main.\n");
        return EXIT_SUCCESS;
    }

    return EXIT_SUCCESS;
}