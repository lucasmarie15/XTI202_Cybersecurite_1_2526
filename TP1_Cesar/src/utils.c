#include "utils.h"

/* -------------------------------------------------------------------------
 *  Simple utility implementations
 * ------------------------------------------------------------------------- */

/* Length of a NUL‑terminated string. */
int length(const char *s)
{
    int l = 0;
    while (s[l] != '\0')
        ++l;
    return l;
}

/* Positive modulo (always >= 0). */
int positive_mod(int a, int b)
{
    int r = a % b;
    return (r < 0) ? r + b : r;
}

/* Index of the biggest element in an integer array. */
int get_max_index(const int t[], int n)
{
    int i_max = 0;
    for (int i = 1; i < n; ++i) {
        if (t[i] > t[i_max])
            i_max = i;
    }
    return i_max;
}
