#include "random.h"

// with these two numbers (from donald knuth) the state goes through
// all 2^64 possible values before it repeats.
#define MULTIPLIER 6364136223846793005ULL
#define INCREMENT 1442695040888963407ULL

// 2^53: a double can hold every whole number up to this exactly.
#define TWO_TO_53 9007199254740992.0

dse_random dse_random_start(uint64_t seed) {
    dse_random r = {seed};
    return r;
}

double dse_random_next(dse_random *r) {
    // multiply and add. a result too big for 64 bits wraps around, like a clock after 12.
    r->state = r->state * MULTIPLIER + INCREMENT;
    // keep the top 53 bits, the most random ones, and turn them into a number below 1.
    return (double)(r->state >> 11) / TWO_TO_53;
}
