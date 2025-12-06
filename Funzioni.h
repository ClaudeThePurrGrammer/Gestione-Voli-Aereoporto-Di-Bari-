#ifndef FUNZIONI_H_INCLUDED
#define FUNZIONI_H_INCLUDED
#include "Dati.h"

/**
 * @file Funzioni.h
 * @brief Interfaccia per le funzionalità operative e interattive del sistema.
 *
 * Definisce i prototipi delle funzioni coinvolte nella logica del menu principale,
 * delle ricerche avanzate, dei filtri (compagnia, prezzo) e dell’interazione utente.
 *
 * Fornisce inoltre la dichiarazione dell’enum `categoria` per strutturare i filtri di ricerca.
 *
 * @note Include funzionalità definite in `Funzioni.c`.
 */

/**
 * @enum categoria
 * @brief Enumerazione delle categorie disponibili per la ricerca dei voli.
 */
enum categoria {
    COMPAGNIA,
    DESTINAZIONE,
    PREZZO
};

/**
 * @brief Interfaccia principale del menu utente.
 * @param[in] testa Lista dei voli disponibili.
 * @param[in] testa_persone Lista attuale dei passeggeri.
 * @return Lista aggiornata dei passeggeri dopo eventuali modifiche.
 */
passptr menu(voloptr testa, passptr testa_persone);

/**
 * @brief Effettua la ricerca dei voli in base alla destinazione.
 * @param[in] destinazione Destinazione da ricercare.
 * @param[in] testa Testa della lista dei voli.
 * @param[in] testa_persone Lista attuale dei passeggeri.
 * @return Lista passeggeri aggiornata.
 */
passptr Ricerca(const char* destinazione, voloptr testa, passptr testa_persone);

/**
 * @brief Ordina la lista dei voli per data e orario.
 * @param[in] testa Lista dei voli da ordinare.
 * @return Lista dei voli ordinata per data.
 */
voloptr Insertion_Sort_Data(voloptr testa);

/**
 * @brief Ordina la lista dei voli solo per orario.
 * @param[in] testa Lista dei voli da ordinare.
 * @return Lista dei voli ordinata per orario.
 * @note Funzione dichiarata ma non implementata nel file associato.
 */
voloptr Insertion_Sort_Orario(voloptr testa);

/**
 * @brief Avvia la ricerca avanzata con criteri aggiuntivi.
 * @param[in] testa Lista dei voli disponibili.
 * @param[in] p Lista attuale dei passeggeri.
 * @param[in] dest_fissa Destinazione selezionata nel filtro principale.
 * @return Lista passeggeri aggiornata.
 */
passptr menu_Sottoricerca(voloptr testa, passptr p, const char* dest_fissa);

/**
 * @brief Cerca voli filtrando per compagnia e destinazione.
 * @param[in] testa Lista dei voli.
 * @param[in] p Lista dei passeggeri.
 * @param[in] target Compagnia da cercare.
 * @param[in] dest Destinazione da mantenere fissa.
 * @return Lista passeggeri aggiornata.
 */
passptr cerca_Per_Compagnia(voloptr testa, passptr p, const char* target, const char* dest);

/**
 * @brief Cerca voli filtrando per prezzo massimo e destinazione.
 * @param[in] testa Lista dei voli.
 * @param[in] p Lista dei passeggeri.
 * @param[in] prezzo_max Prezzo massimo accettabile.
 * @param[in] dest Destinazione da mantenere fissa.
 * @return Lista passeggeri aggiornata.
 */
passptr cerca_Per_Prezzo(voloptr testa, passptr p, float prezzo_max, const char* dest);

/**
 * @brief Cerca voli filtrando sia per compagnia che per prezzo massimo.
 * @param[in] testa Lista dei voli.
 * @param[in] p Lista dei passeggeri.
 * @param[in] prezzo_max Prezzo massimo accettabile.
 * @param[in] target Compagnia da cercare.
 * @param[in] dest Destinazione fissa.
 * @return Lista passeggeri aggiornata.
 */
passptr cerca_Per_Entrambe(voloptr testa, passptr p, float prezzo_max, const char* target, const char* dest);

/**
 * @brief Genera in modo casuale un array di posti disponibili.
 * @param[in] posti_Per_Volo Numero totale di posti da generare.
 * @return Array di posti generato dinamicamente.
 */
unsigned int* genera_Posti_Liberi(unsigned int posti_Per_Volo);

/**
 * @brief Permette all’utente di scegliere manualmente un posto.
 * @param[in] array Array dei posti disponibili.
 * @param[in] posti_Per_Volo Numero dei posti disponibili.
 * @return Posto selezionato.
 */
unsigned int assegna_Posto_Manuale(unsigned int array[], unsigned int posti_Per_Volo);

/**
 * @brief Assegna automaticamente un posto disponibile casuale.
 * @param[in] array Array dei posti disponibili.
 * @param[in] posti_Per_Volo Numero dei posti disponibili.
 * @return Posto selezionato.
 */
unsigned int assegna_Posto_Automatico(unsigned int array[], unsigned int posti_Per_Volo);

/**
 * @brief Crea una copia dell'array dei posti disponibili.
 * @param[in] array Array originale.
 * @param[in] n_posti Numero di elementi da copiare.
 * @return Nuovo array copiato.
 */
unsigned int* copia_array(unsigned int array[], unsigned int n_posti);

/**
 * @brief Rimuove un posto selezionato dall’array dei posti disponibili.
 * @param[in,out] array Array dei posti disponibili da modificare.
 * @param[in,out] n_posti Puntatore al numero attuale dei posti (verrà decrementato).
 * @param[in] scelta Posto da rimuovere.
 */
void rimuovi_Posto(unsigned int array[], unsigned int* n_posti, unsigned int scelta);

/**
 * @brief Gestisce la prenotazione del volo selezionato da parte dell’utente.
 * @param[in] v Array di voli disponibili.
 * @param[in] testa_persone Testa della lista passeggeri.
 * @param[in] trovati Numero di voli filtrati disponibili.
 * @return Lista aggiornata dei passeggeri.
 */
passptr Prenota_Volo(voloptr v[], passptr testa_persone, unsigned int trovati);

/**
 * @brief Associa un volo ad un biglietto in base alla data.
 * @param[in] v Lista dei voli disponibili.
 * @param[in] giorno Giorno della partenza.
 * @param[in] mese Mese della partenza.
 * @return Puntatore al volo associato.
 * @note Funzione dichiarata ma non definita nel file di implementazione.
 */
voloptr associa_Biglietto(voloptr v, unsigned int giorno, unsigned int mese);

/**
 * @brief Calcola il costo aggiuntivo per il bagaglio da stiva.
 * @param[in] prezzo Prezzo base del biglietto.
 * @return Sovrapprezzo calcolato.
 */
float calcolo_Bagaglio_Da_Stiva(float prezzo);

/**
 * @brief Calcola il costo aggiuntivo per il bagaglio a mano.
 * @param[in] prezzo Prezzo base del biglietto.
 * @return Sovrapprezzo calcolato.
 */
float calcolo_Bagaglio_A_Mano(float prezzo);

/**
 * @brief Reinserisce un posto nell'array mantenendo l'ordine crescente.
 * @param[in,out] array Array dei posti disponibili.
 * @param[in,out] n_posti Puntatore al numero di posti disponibili (verrà incrementato).
 * @param[in] posto Posto da reinserire.
 */
void reinserisci_posto_ordinato(unsigned int array[], unsigned int* n_posti, unsigned int posto);

#endif // FUNZIONI_H_INCLUDED
