/* si_format.c */

/* includes */
#include "si_format.h"
#include <stdio.h>
#include <string.h>

/* defines */
#define LCD_COLS 16
#define OHM "\xF4"

void si_format(float value, const char *unit, char *buf, size_t len)
{
	if (len > 0) {
		buf[0] = '\0'; /* empty string for now, so the test runs and fails */
	}
}
