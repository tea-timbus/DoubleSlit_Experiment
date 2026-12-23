#ifndef DSE_SERVICES_PARTICLES_H
#define DSE_SERVICES_PARTICLES_H

#include "random.h"
#include "vector.h"

// picks where one particle lands: the position of one point of the screen.
// a point is picked more often the brighter it is, and a dark point never.
// returns -1 if the screen has no light at all,
// or a brightness that is negative, infinite or not a number.
int dse_particle_land(const dse_vector *screen, dse_random *r);

#endif
