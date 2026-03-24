#ifndef VIGENERE_H
#define VIGENERE_H

/* -------------------------------------------------------------------------
 *  Vigenère cipher utilities (including a simple cryptanalysis)
 * ------------------------------------------------------------------------- */

/* Encrypt `plain` with the Vigenère key `key`. */
char *vigenere(const char *plain, const char *key);

/* Decrypt `cipher` with the Vigenère key `key`. */
char *inverse_vigenere(const char *cipher, const char *key);

/* -------------------  BONUS – cryptanalysis  ------------------------------ */

/* Try every key length from 1 to `max_size` and display the guessed key
   and the corresponding plaintext. */
void decipher_vigenere(const char *cipher, int max_size);

#endif /* VIGENERE_H */
