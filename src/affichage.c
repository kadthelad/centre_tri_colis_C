#include "../includes/pipes.h"

int main(void) {
    int log = open("log.txt", O_WRONLY | O_CREAT | O_TRUNC, S_IWUSR | S_IRUSR);

    if (log == -1) {
        perror("Erreur open");
        return EXIT_FAILURE;
    }

    // écrire le code pour écrire dans le fichier log avec un pipe
}