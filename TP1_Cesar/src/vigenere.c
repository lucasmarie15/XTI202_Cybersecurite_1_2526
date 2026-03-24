#include "vigenere.h"
#include "cesar.h"   /* we reuse the `shift()` function */
#include "utils.h"
#include <stdlib.h>
#include <ctype.h>
#include <stdio.h>
#include <locale.h>          /* only if you want to set a locale, optional */


/* -------------------------------------------------------------------------
 *  Vigenère encryption / decryption (using the Caesar `shift` routine)
 * ------------------------------------------------------------------------- */
char *vigenere(const char *plain, const char *key)
{
    if (!plain || !key || length(key) == 0) return NULL;

    int l = length(plain);
    int n = length(key);
    char *cipher = malloc(l + 1);
    if (!cipher) return NULL;

    for (int i = 0, j = 0; i < l; ++i) {
        unsigned char c = (unsigned char)plain[i];   /* <‑‑ cast */
        if (isalpha(c)) {
            char key_char = toupper((unsigned char)key[j % n]);
            int d = key_char - 'A';
            cipher[i] = shift(c, d);
            ++j;
        } else {
            cipher[i] = plain[i];
        }
    }
    cipher[l] = '\0';
    return cipher;
}

/* ------------------------------------------------------------------------- */
char *inverse_vigenere(const char *cipher, const char *key)
{
    if (!cipher || !key || length(key) == 0) return NULL;

    int l = length(cipher);
    int n = length(key);
    char *plain = malloc(l + 1);
    if (!plain) return NULL;

    for (int i = 0, j = 0; i < l; ++i) {
        unsigned char c = (unsigned char)cipher[i];
        if (isalpha(c)) {
            char key_char = toupper((unsigned char)key[j % n]);
            int d = key_char - 'A';
            plain[i] = shift(c, -d);
            ++j;
        } else {
            plain[i] = cipher[i];
        }
    }
    plain[l] = '\0';
    return plain;
}

/* -------------------------------------------------------------------------
 *  Helper for the cryptanalysis: frequency analysis on every k‑th letter.
 * ------------------------------------------------------------------------- */
static int frequency_analysis_step_k(int nb_occ[26],
                                   const char *s,
                                   int len,
                                   int i,
                                   int k)
{
    for (int j = 0; j < 26; ++j) nb_occ[j] = 0;

    int letter_index = 0;                 /* compte uniquement les lettres */
    for (int pos = 0; pos < len; ++pos) {
        unsigned char c = (unsigned char)s[pos];
        if (isalpha(c)) {
            if (letter_index % k == i) {
                if (islower(c))
                    ++nb_occ[c - 'a'];
                else
                    ++nb_occ[c - 'A'];
            }
            ++letter_index;
        }
    }

    int max_idx = get_max_index(nb_occ, 26);
    return positive_mod(max_idx - 4, 26);   /* on suppose que ‘E’ est la plus fréquente */
}

/* -------------------------------------------------------------------------
 *  Try a **fixed** key length `k`, guess the key and display the result.
 * ------------------------------------------------------------------------- */
static void decipher_vigenere_fixed_size(const char *cipher, int k)
{
    int nb_occ[26];
    int len = length(cipher);
    char *key = malloc(k + 1);
    if (!key) return;

    for (int i = 0; i < k; ++i) {
        int d = frequency_analysis_step_k(nb_occ,
                                         cipher,
                                         len,
                                         i,
                                         k);
        key[i] = (char)('A' + d);
    }
    key[k] = '\0';

    printf("  -> guessed key : %s\n", key);
    char *plain = inverse_vigenere(cipher, key);
    if (plain) {
        printf("  -> plaintext   : %s\n\n", plain);
        free(plain);
    }
    free(key);
}

/* -------------------------------------------------------------------------
 *  Public entry point for the bonus: test every key length from 1 to max.
 * ------------------------------------------------------------------------- */
void decipher_vigenere(const char *cipher, int max_size)
{
    if (!cipher || max_size <= 0) return;

    printf("=== Vigenère cryptanalysis (key length 1 … %d) ===\n", max_size);
    for (int k = 1; k <= max_size; ++k) {
        printf("\n[ key length = %d ]\n", k);
        decipher_vigenere_fixed_size(cipher, k);
    }
}
