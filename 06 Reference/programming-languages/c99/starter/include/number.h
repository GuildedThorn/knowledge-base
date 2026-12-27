#ifndef NUMBER_H
#define NUMBER_H

/* Parse a decimal int with no whitespace or trailing bytes.
 * Optional + or - is accepted. Return 0 on success, -1 on error.
 * text and out must be non-NULL. On error, *out is unchanged.
 */
int number_parse(const char *text, int *out);

#endif
