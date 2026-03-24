#ifndef UTILS_H
#define UTILS_H

/* -------------------------------------------------------------------------
 *  Miscellaneous helpers used by all modules
 * ------------------------------------------------------------------------- */

/* Length of a NUL‑terminated string. */
int length(const char *s);

/* Positive modulo: result is always in [0 , b‑1]. */
int positive_mod(int a, int b);

/* Return the index of the maximum element in `t[0..n‑1]`. */
int get_max_index(const int t[], int n);

#endif /* UTILS_H */
