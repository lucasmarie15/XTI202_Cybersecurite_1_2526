/* -------------------------------------------------------------------------
 *  Test driver for the whole TP‑1 project
 * ------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include "cesar.h"
#include "vigenere.h"
#include "utils.h"          /* for get_max_index() */

int main(void)
{
    /* -------------------------------------------------------------
     *  Q1 – Caesar (fixed shift = 3)
     * ------------------------------------------------------------- */
    printf("===== Q1 : Caesar =====\n");
    char *enc1 = caesar("EFREI");
    if (enc1) {
        printf("EFREI -> %s\n", enc1);
        free(enc1);
    }

    char *enc1b = caesar("Hello World");
    if (enc1b) {
        printf("Hello World -> %s\n", enc1b);
        free(enc1b);
    }

    /* -------------------------------------------------------------
     *  Q2 – Decrypt a message that was encrypted with a shift of +3
     * ------------------------------------------------------------- */
    printf("\n===== Q2 : Dechiffrer message de Caesar =====\n");
    char *dec2 = shift_cipher("DOHD MDFWD HVW", -3);
    if (dec2) {
        printf("DOHD MDFWD HVW -> %s\n", dec2);
        free(dec2);
    }

    /* -------------------------------------------------------------
     *  Q3 – Shift cipher with arbitrary d
     * ------------------------------------------------------------- */
    printf("\n===== Q3 : Shift cipher =====\n");
    char *enc3 = shift_cipher("EFREI", 3);
    if (enc3) {
        printf("EFREI (d=3) -> %s\n", enc3);
        free(enc3);
    }

    char *enc3b = shift_cipher("EFREI", 5);
    if (enc3b) {
        printf("EFREI (d=5) -> %s\n", enc3b);
        free(enc3b);
    }

    /* -------------------------------------------------------------
     *  Q4‑5 – Frequency analysis on a given ciphertext
     * ------------------------------------------------------------- */
    printf("\n===== Q4‑5 : Analyse frequentielle =====\n");
    const char *texte_chiffre =
        "Esp Nlpdlc ntaspc td ylxpo lqepc Ufwtfd Nlpdlc, hsz, lnnzcotyr ez "
        "Dfpezytfd, fdpo te htes l dstqe zq escpp (L mpnzxtyr O hspy pyncjaetyr, "
        "lyo O mpnzxtyr L hspy opncjaetyr) ez aczepne xpddlrpd zq xtwtelcj "
        "dtrytqtnlynp.";

    int nb_occ[26] = {0};
    frequency(texte_chiffre, nb_occ);
    printf("Frequences des lettres :\n");
    for (int i = 0; i < 26; ++i) {
        if (nb_occ[i] > 0)
            printf("  %c : %d\n", 'A' + i, nb_occ[i]);
    }

    int max_idx = get_max_index(nb_occ, 26);
    printf("Caractere le plus frequent : %c\n", 'A' + max_idx);

    /* -------------------------------------------------------------
     *  Q6 – Automatic decipher of the previous ciphertext
     * ------------------------------------------------------------- */
    printf("\n===== Q6 : Decipher Caesar =====\n");
    char *dec6 = decipher_caesar(texte_chiffre);
    if (dec6) {
        printf("Texte dechiffre :\n%s\n", dec6);
        free(dec6);
    }

    /* -------------------------------------------------------------
     *  Q8 – Vigenère encryption
     * ------------------------------------------------------------- */
    printf("\n===== Q8 : Vigenere =====\n");
    char *enc8 = vigenere("EFREIPARIS", "ABCD");
    if (enc8) {
        printf("EFREIPARIS (cle ABCD) -> %s\n", enc8);
        free(enc8);
    }

    /* -------------------------------------------------------------
     *  Q9 – Vigenère decryption (known key)
     * ------------------------------------------------------------- */
    printf("\n===== Q9 : Inverse Vigenere =====\n");
    char *dec9 = inverse_vigenere("EGTHIQCUIT", "ABCD");
    if (dec9) {
        printf("EGTHIQCUIT (cle ABCD) -> %s\n", dec9);
        free(dec9);
    }

    /* -------------------------------------------------------------
     *  Q10 – Decrypt a Vigenère message with a *known* short key
     * ------------------------------------------------------------- */
    printf("\n===== Q10 : Dechiffrer message Vigenere =====\n");
    char *dec10 = inverse_vigenere("KDAPUBMDZZEBS", "BDX");
    if (dec10) {
        printf("KDAPUBMDZZEBS (cle BDX) -> %s\n", dec10);
        free(dec10);
    }

    /* -------------------------------------------------------------
     *  BONUS – Cryptanalysis of a Vigenère ciphertext
     * ------------------------------------------------------------- */
    printf("\n===== BONUS : Cryptanalyse Vigenere =====\n");
    const char *texte_vigenere =
        "Nm jlzhngl ug Kpkvpmgl r mil igqccievm ki pwbivvwatz wqqh el kdbvj "
        "ltz jkmrsij mi mc i lbzubt tcwaxlyiu khvzcvilw. Qa r'gai tru "
        "xuhzuxtuwrdtt h'wbxsmjgz br fmrhprim jsdom zysubxaykkwc "
        "ecrppiikkyjl, p'xttftbt ulgtal ggzbbxrvqdu uga sikvztz ug "
        "a'ecrppiik kduzzgvi. C'ikhrkcot hl kwpjwtm ki Emhhv gai h'gbgl "
        "vpbxlvvomca uéilvdkvt trt ah cgbiyi scx hfpvt pv ltjeccot. Dcqh, "
        "rxica Mkotuiig, Nmfxic Frvbxzxr Jtspruw hzrkb wvfrwhl lp ilp "
        "ughaidg (yigtqh trt al gjghpgzgv Nmrojpaxzubp hvntp Tftbp ulk h'ie "
        "qcztztm zeeu rpxvt Qlpfuw), fw roetwv kij kdyvvuxduhrpbh hzuxdzi "
        "f'jui ombl xtqasi scx hfpvt yeg hbmkg sl ggzbbxrvqduw fm s'rnxwhfvv "
        "roetwvt ejuwrpiv i brv wj tcwaxlyiu alxktmh. Tjqumvvomca vv "
        "slgyknuyidgvi hvoickiev ah xtqasi gb br owi gcgn. Pvu alxktmh hl "
        "uda tnmu wfpb bxznqhlij lt pr utti hiçse yjl gqcg pv kwpjwtmblrk lt "
        "Zzimclvv, bhmj qckmhwmca c'ccl uga wiiocihxzqvh hv tp kiktal vv cvr "
        "wv kitctpni. I wvzqzx, cc rvrecqhzeeem ki ni nvzntt rv xtyqvv ehw c "
        "tspv atbpv lt hvepxmjigz si omhzexg, wyzuyj'mc npbx nm tsk kalj. "
        "Ktwiefica cg romwhzttiev tzx uchjigvqqsi fmh qvomh ekvifbij yjl "
        "tgtjp ug Kpkvpmgl.";

    /* Try key lengths from 1 to 10 – you can increase the upper bound if you
       want to explore longer keys. */
    decipher_vigenere(texte_vigenere, 10);

    return EXIT_SUCCESS;
}
