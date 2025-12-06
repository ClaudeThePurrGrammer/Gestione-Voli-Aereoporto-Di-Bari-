#include <stdio.h>
#include <stdlib.h>
#include "Funzioni.h"
#include "Dati.h"
#include "File.h"
#include "Input-Output.h"
#include <time.h>
#include <stddef.h>

/**
 * @file MAIN.c
 * @brief Sistema di gestione prenotazioni voli con assegnazione personalizzata.
 *
 * Il programma consente di simulare la prenotazione di voli aerei generando dinamicamente:
 * - Lista di voli con compagnia, destinazione, data, orario, prezzo e posti disponibili
 * - Registrazione dei passeggeri con nome, cognome, data di nascita e assegnazione del volo
 * - Gestione del posto selezionato e calcolo di eventuali supplementi per il bagaglio
 * - Ordinamento dei voli per data e gestione completa della memoria dinamica
 * - Scrittura su file testuali per tracciare voli e prenotazioni effettuate
 *
 * Il programma è progettato in stile modulare, con ADT (tipi di dato astratto) e puntatori opachi,
 * per mantenere un'architettura pulita, estensibile e compatibile con future aggiunte.
 *
 * @note Progetto sviluppato da:
 * - Claudio Andriani
 * - Vito Azzollini
 * - Mattia Campi

 */
int main() {
    /**
     * @brief Pulisce il file delle prenotazioni precedenti (Persone.txt).
     *
     * Garantisce che il sistema parta da una situazione pulita.
     */
    pulisci_file_persone();

    /**
     * @brief Inizializza il generatore di numeri casuali.
     *
     * Necessario per creare date, orari, compagnie, e prezzi in modo randomico.
     */
    srand(time(NULL));

    /**
     * @brief Puntatore alla testa della lista dei voli disponibili.
     */
    voloptr testa = NULL;

    /**
     * @brief Puntatore alla testa della lista dei passeggeri registrati.
     */
    passptr testa_persone = NULL;

    /**
     * @brief Crea e popola la lista dei voli con dati casuali.
     */
    CreaLista_Volo(&testa);

    /**
     * @brief Salva i dati dei voli in formato testuale nel file Voli.txt.
     */
    Scrivi_Voli_File_Testo(testa);

    /**
     * @brief Ordina la lista dei voli secondo la data di partenza.
     */
    testa = Insertion_Sort_Data(testa);

    /**
     * @brief Pulisce lo schermo per dare un effetto visivo ordinato.
     */
    pulisci_schermo();

    /**
     * @brief Stampa il banner di benvenuto all’avvio del sistema.
     */
    stampa_banner_benvenuto();

    /**
     * @brief Avvia il menu principale e consente le interazioni con l’utente.
     * @return Aggiorna la lista dei passeggeri a seconda delle operazioni scelte.
     */
    pulisci_schermo();
    testa_persone = menu(testa, testa_persone);

    /**
     * @brief Termina correttamente il programma.
     */
    return 0;
}
