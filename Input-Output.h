#ifndef INPUT_OUTPUT_H_INCLUDED
#define INPUT_OUTPUT_H_INCLUDED
#include <stdio.h>
#include <stdlib.h>
#include "Dati.h"


/**
 * @file Input-Output.h
 * @brief Header per funzioni grafiche e interfaccia utente.
 *
 * Contiene prototipi per:
 * - Banner di benvenuto
 * - Menu principali e secondari
 * - Selettori interattivi e mappe posti disponibili
 * - Gestione di input ricorsivi e messaggi d’errore
 *
 * @note Tutte le funzioni sono definite in `Input-Output.c`.
 */

/**
 * @brief Stampa il banner iniziale di benvenuto all'avvio del programma.
 */
void stampa_banner_benvenuto();
/**
 * @brief Visualizza il menu principale con le opzioni disponibili.
 */
void stampa_menu_principale();
/**
 * @brief Pulisce il buffer dell'input standard per evitare letture indesiderate.
 */
void clear_input_buffer();

/**
 * @brief Esegue una pausa visiva e pulisce il contenuto del terminale.
 */
void pulisci_schermo();

/**
 * @brief Stampa tutte le informazioni dettagliate di un volo.
 * @param v Puntatore alla struttura del volo da visualizzare.
 */
void stampaVolo(voloptr);
/**
 * @brief Gestisce l'inserimento della destinazione da parte dell'utente e ne verifica la validità.
 * @return Puntatore a stringa contenente la destinazione validata.
 */
char* scelta_destinazione();
/**
 * @brief Mostra le destinazioni disponibili per la selezione.
 */
void stampa_menu_destinazioni();
/**
 * @brief Visualizza un messaggio generico per input non valido.
 */
void invalid_Input();
/**
 * @brief Mostra le opzioni di filtro disponibili per la ricerca avanzata di voli.
 */
void stampa_filtri_ricerca();
/**
 * @brief Chiede all'utente la modalità di assegnazione del posto.
 * @return 1 per scelta manuale, 2 per assegnazione automatica.
 */
unsigned int scelta_Assegna_Posto ();

/**
 * @brief Consente all'utente di scegliere il volo da una lista disponibile.
 * @param v Array di voli filtrati.
 * @param trovati Numero di voli disponibili.
 * @return Puntatore al volo selezionato.
 */
voloptr scegli_Volo(voloptr v[], unsigned int trovati);
/**
 * @brief Mostra visivamente i posti disponibili suddivisi per fila.
 * @param array Array contenente i posti liberi.
 * @param n_posti Numero totale di posti disponibili.
 */
void stampa_Posti_Disponibili(unsigned int array[], unsigned int n_posti);
/**
 * @brief Chiede all'utente se vuole aggiungere bagagli e quale tipo.
 * @return Codice della scelta: 0, 1 o 2.
 */
unsigned int Inserisci_Bagaglio();
/**
 * @brief Visualizza tutte le prenotazioni effettuate.
 * @param testa Puntatore alla lista dei passeggeri.
 * @return Numero totale di prenotazioni stampate.
 */
unsigned int stampa_Prenotazioni(passptr);
/**
 * @brief Rimuove il carattere newline da una stringa acquisita con fgets.
 * @param str Puntatore alla stringa da modificare.
 */
void rimuovi_newline(char*);

#endif // INPUT_OUTPUT_H_INCLUDED
