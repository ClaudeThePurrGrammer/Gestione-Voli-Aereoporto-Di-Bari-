#ifndef FILE_H_INCLUDED
#define FILE_H_INCLUDED
#include "Dati.h"


/**
 * @file File.h
 * @brief Interfaccia per la gestione dei file testuali del sistema.
 *
 * Questo header definisce le funzioni per salvare i dati dei voli e dei passeggeri
 * nei file testuali "Voli.txt" e "Persone.txt", nonché per la pulizia del file
 * delle prenotazioni all'avvio del programma.
 */

/**
 * @brief Scrive nel file "Voli.txt" i dettagli di tutti i voli disponibili.
 *
 * Ogni volo viene formattato con compagnia, destinazione, data, orario, prezzo e posti.
 *
 * @param[in] corrente Puntatore alla testa della lista dei voli.
 */
void Scrivi_Voli_File_Testo(voloptr corrente);

/**
 * @brief Scrive nel file "Persone.txt" i dettagli dei passeggeri registrati.
 *
 * Per ciascun passeggero, salva nome, cognome, data di nascita, codice del volo,
 * posto assegnato e prezzo pagato.
 *
 * @param[in] corrente Puntatore alla testa della lista dei passeggeri.
 * @param[in] rif Puntatore al volo di riferimento.
 */
void Scrivi_Persone_File_Testo(passptr corrente, voloptr rif);

/**
 * @brief Cancella il contenuto del file "Persone.txt".
 *
 * La funzione apre il file in modalità scrittura e lo chiude immediatamente,
 * sovrascrivendo tutti i dati precedenti.
 */
void pulisci_file_persone();

/**
 * @brief Dichiarazione di file globale (non utilizzato nel codice attuale).
 */
FILE fp;

#endif // FILE_H_INCLUDED
