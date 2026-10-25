#include "../includes/pipes.h"

int main(void) {
    int fd = open("../test", O_RDONLY);
    if (fd == -1) {
        perror("Erreur open");
        return EXIT_FAILURE;
    }

    char buf[64];
    ssize_t n = read(fd, buf, sizeof(buf) - 1);

    if (n == -1) {
        perror("Erreur read");
        close(fd);
        return EXIT_FAILURE;
    }

    if (n > 0) {
        buf[n] = '\0';

        if (strcmp(buf, "QUIT") == 0) {
            printf("Arrêt demandé par main.\n");
            close(fd);
            return EXIT_SUCCESS;
        }

        printf("Commande reçue : %s\n", buf);
    }

    close(fd);
    return EXIT_SUCCESS;
}