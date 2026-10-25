#include "../includes/pipes.h"
#include <stdio.h>

int creer_zone(Zone *z, char zone, size_t nb_colis, float poids_total) {
  if (poids_total < 0) {
    fprintf(stderr,
            "creer_zone : poids_total invalide (%.1f), doit etre >= 0\n",
            poids_total);
    return -1;
  }

  z->zone = zone;
  z->nbColis = nb_colis;
  z->poidsTotal = poids_total;
  return 0;
}

void maj_poids_total(Zone *z, float poids) { z->poidsTotal += poids; }

void ajouter_un_colis(Zone *z) { z->nbColis++; }

void *tri_routage(void *arg) {
  printf("hello");
  return NULL;
}

void *maj_zone(void *arg) {
  ArgZone *a = (ArgZone *)arg;
  ajouter_un_colis(a->zone);
  maj_poids_total(a->zone, a->colis.poids);
  return NULL;
}

int main(void) {

  /* On lance les trois taches EN MEME TEMPS */
  Zone a, b, c;

  if (creer_zone(&a, 'A', 0, 0) == -1 || creer_zone(&b, 'B', 0, 0) == -1 ||
      creer_zone(&c, 'C', 0, 0) == -1) {
    return EXIT_FAILURE;
  }

  pthread_t tA, tB, tC;

  pthread_create(&tA, NULL, maj_zone, &a);
  pthread_create(&tB, NULL, maj_zone, &b);
  pthread_create(&tC, NULL, maj_zone, &c);

  /* On attend que les trois soient finies */
  pthread_join(tA, NULL);
  pthread_join(tB, NULL);
  pthread_join(tC, NULL);

  return EXIT_SUCCESS;
}