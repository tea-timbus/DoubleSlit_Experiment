#ifndef DSE_SERVICES_HITS_H
#define DSE_SERVICES_HITS_H

#include "random.h"
#include "vector.h"

#include <stdbool.h>

// the most hits that are kept. after that no more particles land, so memory cannot grow forever.
#define DSE_MAX_HITS 100000

// one particle that landed on the screen.
typedef struct {
    int column;    // the point of the screen where it landed
    double spread; // a random number from 0 to 1. it only spreads the dots over the band when
    // they are drawn, so they are not all on one line. it has no physics meaning.
} dse_hit;

// every particle that has landed so far, like a photo plate that keeps every dot.
// hits that were created must be destroyed at the end.
typedef struct {
    dse_hit *list;     // the hits, the first one first
    int count;         // how many hits so far
    dse_random random; // picks where the next particles land
} dse_hits;

// makes an empty plate. the seed picks the random numbers, so the same seed gives the same hits.
// returns false if there is not enough memory.
bool dse_hits_create(dse_hits *h, uint64_t seed);

// gives the memory back. after this, no hits can be added.
void dse_hits_destroy(dse_hits *h);

// removes all hits, to start again. the random numbers go on, so the new dots are different.
void dse_hits_clear(dse_hits *h);

// sends up to how_many particles at the screen. each one lands where dse_particle_land picks.
// returns how many landed: fewer if the plate gets full, and 0 if the screen has no light,
// has a bad brightness, or how_many is not positive.
int dse_hits_add(dse_hits *h, const dse_vector *screen, int how_many);

#endif
