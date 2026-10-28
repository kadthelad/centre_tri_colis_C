#include "../includes/pipes.h"

int main(void) {
    FILE *fichier = fopen("../fichiers_colis/colis_test.txt", "r");

    if (fichier == NULL) {
        perror("Erreur fopen");
        return EXIT_FAILURE;
    }

    char ligne[128];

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

        if(strcmp(buf, "COLIS") == 0) {
            printf("Traitement d'un colis...\n");
            // à mettre dans une boucle pour pouvoir lire toutes les lignes du fichier
            // à donner au thread tri & routage
            if (fgets(ligne, sizeof(ligne), fichier) != NULL) {
                int id;
                char dest;
                double poids;

                if (sscanf(ligne, " ( %d , %c , %lf )",
                        &id, &dest, &poids) == 3) {
                    printf("ID : %d\n", id);
                    printf("Destination : %c\n", dest);
                    printf("Poids : %.2f\n", poids);
                } else {
                    printf("Format de ligne invalide.\n");
                }
            }

            fclose(fichier);
            return EXIT_SUCCESS;
        }

        printf("Commande reçue : %s\n", buf);
    }

    close(fd);
    return EXIT_SUCCESS;
}