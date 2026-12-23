#include "hits.h"

#include "particles.h"

#include <stdlib.h>

bool dse_hits_create(dse_hits *h, uint64_t seed) {
    h->list = malloc(DSE_MAX_HITS * sizeof(dse_hit));
    h->count = 0;
    h->random = dse_random_start(seed);
    return h->list != NULL;
}

void dse_hits_destroy(dse_hits *h) {
    free(h->list);
    h->list = NULL;
    h->count = 0;
}

void dse_hits_clear(dse_hits *h) {
    h->count = 0;
}

int dse_hits_add(dse_hits *h, const dse_vector *screen, int how_many) {
    int added = 0;
    while (h->list != NULL && added < how_many && h->count < DSE_MAX_HITS) {
        int column = dse_particle_land(screen, &h->random);
        if (column < 0) {
            break; // no particle can land on this screen
        }
        h->list[h->count].column = column;
        h->list[h->count].spread = dse_random_next(&h->random);
        h->count++;
        added++;
    }
    return added;
}
