#ifndef DSE_SERVICES_UNITS_H
#define DSE_SERVICES_UNITS_H

// writes a length (in metres) as text, in the unit that suits it best: m, mm, um or nm.
// for example 0.00025 becomes "250 um" (um means micrometres). nan or infinity become "?".
// at most size characters are written, the closing zero included.
void dse_length_text(double metres, char *text, int size);

#endif
