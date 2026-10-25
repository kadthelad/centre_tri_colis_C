#include "../includes/pipes.h"

int main(void) {
    if (mkfifo("../test", 0600) == -1 && errno != EEXIST) {
        perror("Erreur mkfifo");
        return EXIT_FAILURE;
    }

    char commande[64];

    printf("Ecrivez votre commande (COLIS, ETAT ou QUIT) : ");
    scanf("%63s", commande);

    int fd = open("../test", O_WRONLY);
    if (fd == -1) {
        perror("Erreur open");
        return EXIT_FAILURE;
    }

    write(fd, commande, strlen(commande) + 1);
    close(fd);

    return EXIT_SUCCESS;
}
