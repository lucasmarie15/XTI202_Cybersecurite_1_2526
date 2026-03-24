#ifndef CESAR_H
#define CESAR_H

/* -------------------------------------------------------------------------
 *  Caesar / shift cipher utilities
 * ------------------------------------------------------------------------- */

/* Return the character `c` shifted by `d` positions (wrap‑around, keep case). */
char shift(char c, int d);

/* Caesar cipher with a fixed shift of 3. */
char *caesar(const char *plain_text);

/* Shift cipher with an arbitrary shift `d`. */
char *shift_cipher(const char *plain_text, int d);

/* Fill `nb_occ[26]` with the number of occurrences of each letter (A‑Z). */
void frequency(const char *text, int nb_occ[]);

/* Try to decipher a text that was encrypted with a shift cipher
   (assumes the most frequent letter corresponds to ‘E’). */
char *decipher_caesar(const char *cipher);

#endif /* CESAR_H */
