/* test_si_format.c */

/* includes */
#include <stdio.h>
#include <string.h>
#include "si_format.h"

/* defines */
#define LCD_COLS 16
#define OHM "\xF4"

static void print_lcd(const char *s)
{
	for (size_t i = 0; s[i] != '\0'; i++)
	{
		if ((unsigned char)s[i] == 0xF4)
		{
			printf("Ω");
		}
		else
		{
			putchar(s[i]);
		}
	}
}

/* check runs one test case and tells us if si_format got it right */
static void check(float value, const char *unit, const char *expected)
{
	char buf[LCD_COLS + 1];
	si_format(value, unit, buf, sizeof(buf));

	if (strcmp(buf, expected) == 0) 
	{
		printf("PASS got: \"");
	} 
	else
	{
		printf("FAIL got: \"");
	}
	print_lcd(buf);
	printf("\" expected: \"");
	print_lcd(expected);
	printf("\"\n");
}

int main(void)
{
	check(4.7e-8f,  "F", "47.0nF"); /* going down a prefix */
	check(2200.0f,  OHM, "2.20k" OHM); /* going up a prefix */
	check(0.1f,     "H", "100mH"); /* 0 decimal places */
	check(1e6f,     OHM, "1.00M" OHM); /* two steps up */
	check(10.0f,    OHM, "10.0" OHM); /* 1 decimal place */
	check(9.996f,   OHM, "10.0" OHM); /* rounds up into 1 decimal place */
	check(99.96f,   OHM, "100" OHM); /* rounds up into 0 decimal places */
	check(999.7f,   OHM, "1.00k" OHM); /* rounds up into the next prefix */
	check(99.7f,    OHM, "99.7" OHM); /* just below the 0-decimal cut-off */
	check(-2200.0f, OHM, "-2.20k" OHM); /* negative */
	check(0.0f,     OHM, "0.00" OHM); /* zero */
	return 0;
}
