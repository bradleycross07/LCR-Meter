/* si_format.h */
#ifndef SI_FORMAT_H
#define SI_FORMAT_H

#include <stddef.h>

/* this will convert a value into a string with an SI prefix
   e.g. 5.1e-8 with "F" gives "51.0nF". 2200 with "Ω" gives "2.20kΩ" 
   value is the number in base units, unit is the text at the end
   buf is where the string is written, len is the size of the buf 
   returns nothing, the result is in buf */
void si_format(float value, const char *unit, char *buf, size_t len);

#endif
