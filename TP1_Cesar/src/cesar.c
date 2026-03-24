#include "cesar.h"
#include "utils.h"
#include <stdlib.h>
#include <ctype.h>

/* -------------------------------------------------------------------------
 *  Caesar / shift cipher implementation
 * ------------------------------------------------------------------------- */

/* Shift one character (keeping case, leaving non‑letters untouched). */
char shift(char c, int d)
{
    if (c >= 'a' && c <= 'z')
        return (char)('a' + positive_mod(c - 'a' + d, 26));
    if (c >= 'A' && c <= 'Z')
        return (char)('A' + positive_mod(c - 'A' + d, 26));
    return c;
}

/* -------------------------------------------------------------------------
 *  Helper: allocate a new string and apply a given shift to every character.
 * ------------------------------------------------------------------------- */
static char *apply_shift(const char *src, int d)
{
    if (!src) return NULL;

    int l = length(src);
    char *dst = malloc(l + 1);
    if (!dst) return NULL;

    for (int i = 0; i < l; ++i)
        dst[i] = shift(src[i], d);
    dst[l] = '\0';
    return dst;
}

/* Fixed shift = 3 (classic Caesar). */
char *caesar(const char *plain_text)
{
    return apply_shift(plain_text, 3);
}

/* Arbitrary shift `d`. */
char *shift_cipher(const char *plain_text, int d)
{
    return apply_shift(plain_text, d);
}

/* -------------------------------------------------------------------------
 *  Frequency analysis
 * ------------------------------------------------------------------------- */
void frequency(const char *text, int nb_occ[])
{
    if (!text || !nb_occ) return;

    for (int i = 0; i < 26; ++i) nb_occ[i] = 0;

    for (int i = 0; text[i] != '\0'; ++i) {
        char c = text[i];
        if (c >= 'a' && c <= 'z')
            ++nb_occ[c - 'a'];
        else if (c >= 'A' && c <= 'Z')
            ++nb_occ[c - 'A'];
    }
}

/* -------------------------------------------------------------------------
 *  Automatic de‑cryption of a shift cipher (assumes the most frequent letter
 *  corresponds to ‘E’).  The function returns a freshly allocated string.
 * ------------------------------------------------------------------------- */
char *decipher_caesar(const char *cipher)
{
    if (!cipher) return NULL;

    int nb_occ[26] = {0};
    frequency(cipher, nb_occ);

    int most_frequent = get_max_index(nb_occ, 26);
    /* ‘E’ is the 4‑th letter (0‑based index = 4). */
    int d = positive_mod(most_frequent - 4, 26);

    /* To undo the encryption we shift **backwards** by `d`. */
    return shift_cipher(cipher, -d);
}
