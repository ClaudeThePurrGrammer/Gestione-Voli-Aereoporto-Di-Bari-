#include <stdlib.h>
#include <stdio.h>
#include "Dati.h"

/**
 * @file File.c
 * @brief Gestione della persistenza dei dati tramite file testuali.
 *
 * Permette:
 * - Salvataggio ordinato dei dati voli e passeggeri
 * - Aggiornamento dinamico del file Persone.txt
 * - Ripristino dello stato iniziale all’avvio
 *
 * @note Tutti i salvataggi sono in formato leggibile e commentato.
 */

/**
 * @brief Scrive i dettagli dei voli disponibili nel file "Voli.txt".
 *
 * La funzione scorre la lista dei voli e per ciascun nodo stampa i campi:
 * compagnia, destinazione, data, orario, prezzo e numero di posti disponibili.
 * I dati vengono formattati in modo leggibile per il file di testo.
 *
 * @param[in] corrente Puntatore alla testa della lista dei voli.
 */
void Scrivi_Voli_File_Testo(voloptr corrente) {
    FILE *fp = fopen("Voli.txt", "w");
    if (fp == NULL) {
        printf("\033[31m[!] Errore apertura file Voli.txt\033[0m\n");
        return;
    }

    // === Scrittura dati volo ===
    while (corrente != NULL) {
        fprintf(fp, "Compagnia: %s\n", estrai_compagnia(corrente));
        fprintf(fp, "Posti disponibili: %u\n", estrai_posti(corrente));
        fprintf(fp, "Destinazione: %s\n", estrai_destinazione(corrente));
        fprintf(fp, "Data: %02u/%02u/%04u\n",
                estrai_giorno(corrente),
                estrai_mese(corrente),
                estrai_anno(corrente));
        fprintf(fp, "Orario: %02u:%02u\n",
                estrai_ora(corrente),
                estrai_minuti(corrente));
        fprintf(fp, "Prezzo: %.2f EUR\n", estrai_prezzo(corrente));
        fprintf(fp, "--------------------------\n");

        corrente = estrai_nodo_successivo(corrente);
    }

    fclose(fp);
    printf("\033[32m[-] Voli salvati in Voli.txt\033[0m\n");
}
/**
 * @brief Scrive i dati dei passeggeri registrati nel file "Persone.txt".
 *
 * Per ogni passeggero con volo associato, stampa:
 * nome, cognome, data di nascita, identificativo del volo,
 * numero di posto assegnato e prezzo pagato.
 * Il file viene sovrascritto completamente ad ogni chiamata.
 *
 * @param[in] corrente Puntatore alla testa della lista dei passeggeri.
 * @param[in] rif Puntatore al volo di riferimento (usato per salvataggio contestuale).
 */
void Scrivi_Persone_File_Testo(passptr corrente, voloptr rif) {
    FILE *fp = fopen("Persone.txt", "w");  // append mode

    if (fp == NULL) {
        perror("[!] Errore apertura Persone.txt");
        return;
    } else {
        printf("\033[32m[-] File aperto correttamente.\033[0m\n");
    }

    if (corrente == NULL) {
        printf("\033[33m[!] Lista passeggeri vuota.\033[0m\n");
        fclose(fp);
        return;
    }

    fprintf(fp, "==== Prenotazione ====\n");

    while (corrente != NULL) {
            if(estrai_indirizzo_biglietto(corrente)!=NULL){
        fprintf(fp, "Nome: %s\n", estrai_Nome_Persona(corrente));
        fprintf(fp, "Cognome: %s\n", estrai_Cognome_Persona(corrente));
        fprintf(fp, "Data nascita: %02d/%02d/%04d\n",
                estrai_giorno_nascita(estrai_data_nascita(corrente)),
                estrai_mese_nascita(estrai_data_nascita(corrente)),
                estrai_anno_nascita(estrai_data_nascita(corrente)));
        fprintf(fp, "Codice volo (ID): %016lX\n", (unsigned long)estrai_indirizzo_biglietto(corrente));
        fprintf(fp, "Numero di posto: %u\n", estrai_Id_Posto_Persona(corrente));
        fprintf(fp, "Prezzo pagato: %.2f EUR\n", estrai_prezzo_pagato(corrente));
        fprintf(fp, "--------------------------\n");

        }corrente = estrai_Persona_Successiva(corrente);
    }

    fprintf(fp, "\n");
    fclose(fp);
    printf("\033[32m[-] Dati scritti su Persone.txt\033[0m\n");
}
/**
 * @brief Cancella il contenuto del file "Persone.txt".
 *
 * La funzione apre il file in modalità scrittura, sovrascrivendo eventuali dati precedenti,
 * e lo chiude immediatamente. Utile per ripulire lo storico all'avvio del programma.
 */
void pulisci_file_persone() {
    FILE *fp = fopen("Persone.txt", "w");  // sovrascrive tutto
    fclose(fp);
    printf("\033[33m[*] File Persone.txt ripulito.\033[0m\n");
}
