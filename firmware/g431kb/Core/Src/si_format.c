/* si_format.c */

/* includes */
#include "si_format.h"
#include <stdio.h>

/* defines */
#define NEXT_PREFIX     999.5f   /* 0 decimal places would round up to 1000 */
#define NO_DECIMALS     99.95f   /* 1 decimal place would round up to 100.0 */
#define ONE_DECIMAL     9.995f   /* 2 decimal places would round up to 10.00 */
#define SI_STEP         1000.0f  /* each prefix is 1000 times the one before */
#define NO_PREFIX       4        /* index of "" (no prefix) in prefixes */
#define NUM_PREFIXES    (sizeof(prefixes) / sizeof(prefixes[0]))

/* SI prefixes from pico to giga */
static const char *const prefixes[] = { "p", "n", "u", "m", "", "k", "M", "G" };

void si_format(float value, const char *unit, char *buf, size_t len)
{
	/* work with the size of the number, and put the sign back at the end */
	float mag = (value < 0.0f) ? -value : value;
	size_t p = NO_PREFIX;

	if (len == 0) {
		return;
	}

	/* zero never gets above 1 in the loop below, so handle it first */
	if (value == 0.0f) {
		snprintf(buf, len, "0.00%s", unit);
		return;
	}

	/* scale into 1 <= mag < 1000, moving the prefix to match */
	while (mag >= SI_STEP && p < NUM_PREFIXES - 1) {
		mag /= SI_STEP;
		p++;
	}
	while (mag < 1.0f && p > 0) {
		mag *= SI_STEP;
		p--;
	}
	
	/* 999.7 is under 1000, but would print as "1000", so go up one more prefix */
	if (mag >= NEXT_PREFIX && p < NUM_PREFIXES - 1) {
		mag /= SI_STEP;
		p++;
	}

	/* 3 significant figures: 100, 10.0 or 1.00 */
	int decimals;
	if (mag >= NO_DECIMALS)	{
		decimals = 0;
	} 
	else if (mag >= ONE_DECIMAL) {
		decimals = 1;
	}
	else {
		decimals = 2;
	}

	float shown = (value < 0.0f) ? -mag : mag;
	snprintf(buf, len, "%.*f%s%s", decimals, shown, prefixes[p], unit);
}
