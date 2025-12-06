#include <stdio.h>
#include <stdlib.h>
#include<string.h>
#include "Dati.h"
#define POSTI_PER_FILA 6
#define MAX_POSTI 54

/**
 * @file Input-Output.c
 * @brief Funzioni per interfaccia utente, visualizzazione e feedback.
 *
 * Include:
 * - Stampa grafica e menù interattivi
 * - Selezione destinazioni e voli
 * - Mappe visuali dei posti disponibili
 * - Gestione dell’assegnazione manuale o automatica dei posti
 * - Interazione con bagaglio e validazioni di scelta
 *
 * @note Aumenta l’usabilità e la chiarezza del programma per l’utente.
 */


/**
 * @brief Visualizza un banner di benvenuto colorato all'avvio del programma.
 *
 * @post Il banner viene stampato a schermo con formattazione ASCII.
 */
void stampa_banner_benvenuto() {
    printf("\n");
    printf("=====================================\n");
    printf("      \033[32mSISTEMA DI PRENOTAZIONE\033[0m        \n");
    printf("        \033[36mBenvenuto a bordo!\033[0m           \n");
    printf("=====================================\n\n");
}
/**
 * @brief Mostra il menu principale con le opzioni disponibili.
 *
 * @post Le voci del menu vengono stampate sulla console.
 */
void stampa_menu_principale() {
    printf("\n");
    printf("====================================\n");
    printf("*        \033[36mMENU PRINCIPALE\033[0m           *\n");
    printf("====================================\n");
    puts("1) Ricerca voli per categoria");
    puts("2) Annulla prenotazione del volo");
    puts("3) Visualizza prenotazioni");
    puts("4) Termina esecuzione");
    printf("\nScelta: ");
}
/**
 * @brief Gestisce l'inserimento della destinazione da parte dell'utente e ne verifica la validità.
 *
 * @return Una stringa contenente la destinazione valida in stampatello.
 *
 * @pre L'utente deve inserire una destinazione tra quelle elencate.
 * @post Se l'inserimento è corretto, la stringa viene restituita in maiuscolo;
 *       in caso contrario, la funzione si richiama ricorsivamente.
 *
 * @note La stringa viene allocata dinamicamente e deve essere liberata successivamente.
 */
char* scelta_destinazione() {
    unsigned int flag_str = 0;
    char* str = (char*)malloc(30 * sizeof(char));

    do {

        stampa_menu_destinazioni();
        str = is_str(str);
        converte_Stampatello(str);

        if (str_valida(str) == 0) {
            flag_str = 0;
        } else {
            flag_str = 1;
            puts("\033[31mERROR: destinazione non valida.\033[0m\n");
            pulisci_schermo();
            return scelta_destinazione(); // ricorsione
        }
    } while (flag_str == 1);

    return str;
}

/**
 * @brief Mostra il menu di selezione delle destinazioni disponibili.
 *
 * @post Viene stampata una lista formattata delle città disponibili per la selezione.
 */
void stampa_menu_destinazioni() {
    printf("\n");
    printf("=====================================\n");
    printf("*     \033[36mSELEZIONE DESTINAZIONE\033[0m        *\n");
    printf("=====================================\n");
    puts("MILANO - ROMA - SOFIA - BERLINO");
    puts("LONDRA - BARCELLONA - MOSCA - PARIGI");
    printf("\nInserisci destinazione: ");
}

/**
 * @brief Pulisce il buffer dell'input standard per evitare letture sporche.
 *
 * @post Eventuali caratteri residui nella stdin vengono scartati.
 */
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/**
 * @brief Esegue una pausa visiva e pulisce il terminale.
 *
 * @post Il contenuto della console viene rimosso.
 */
void pulisci_schermo(){
    system ("pause");
    system("cls");
}

/**
 * @brief Pulisce solo la riga corrente del terminale senza toccare quelle precedenti.
 *
 * Utilizza sequenze ANSI compatibili con sistemi Windows e Unix.
 */

/**
 * @brief Stampa le informazioni dettagliate di un volo.
 *
 * @param v Puntatore alla struttura del volo da stampare.
 * @pre `v` deve essere un puntatore valido.
 * @post Le informazioni vengono mostrate con colori e formattazione.
 */
void stampaVolo(voloptr v) {
    printf("\033[36mCompagnia:\033[0m %s\n", estrai_compagnia(v));
    printf("\033[36mDestinazione:\033[0m %s\n", estrai_destinazione(v));
    printf("\033[36mData:\033[0m %02d/%02d/%04d\n", estrai_giorno(v), estrai_mese(v), estrai_anno(v));
    printf("\033[36mOrario:\033[0m %02d:%02d\n", estrai_ora(v), estrai_minuti(v));
    printf("\033[36mPrezzo:\033[0m %.2f EUR\n", estrai_prezzo(v));
    printf("\033[36mPosti:\033[0m %u\n", estrai_posti(v));
}

/**
 * @brief Informa l'utente che l'input fornito non è valido.
 *
 * @post Viene stampato un messaggio di errore generico.
 */
void invalid_Input() {
    puts("\033[31mInput non valido. Inserisci SI o NO.\033[0m");
}

/**
 * @brief Mostra le opzioni di filtro disponibili per la ricerca avanzata di voli.
 *
 * @post Le opzioni vengono mostrate a schermo in ordine numerico.
 */
void stampa_filtri_ricerca() {
    printf("=====================================\n");
    printf("*\033[36m        FILTRI DI RICERCA          \033[0m*\n");
    printf("=====================================\n");
    printf("1. Compagnia\n");
    printf("2. Prezzo massimo\n");
    printf("3. Entrambe\n");
}

/**
 * @brief Chiede all'utente come vuole che il posto venga assegnato.
 *
 * @return 1 se manuale, 2 se automatico.
 * @post La scelta viene validata prima di essere restituita.
 */
unsigned int scelta_Assegna_Posto (){
    printf("\n(1)Vuoi scegliere il posto manualmente(aumento di prezzo del 7%%)\n(2)Vuoi che ti venga assegnato automaticamente\n");
    unsigned int scelta;
    do {
        scelta = is_unsigned_int();
        if (scelta!=1&&scelta!=2)
        puts("\033[31mERROR: Invalid input, try again\033[0m");
    }while(scelta!=1&&scelta!=2);
    return scelta;
}

/**
 * @brief Permette all'utente di selezionare un volo tra quelli disponibili.
 *
 * @param v Array di voli filtrati.
 * @param trovati Numero di voli disponibili.
 * @return Il volo selezionato.
 * @post La selezione viene validata ricorsivamente se errata.
 */
voloptr scegli_Volo(voloptr v[], unsigned int trovati) {
    unsigned int i;
    printf("\nSeleziona il numero del volo: ");
    i = is_unsigned_int();

    if (controllo_Scelta_Volo(trovati, i) == 1) {
        return scegli_Volo(v, trovati);  // ricorsione se input errato
    } else {
        return v[i - 1];  // selezione corretta
    }
}


/**
 * @brief Stampa la mappa dei posti disponibili in un volo.
 *
 * @param array Array di posti liberi.
 * @param n_posti Numero totale di posti disponibili.
 * @pre L'array deve essere valido e `n_posti > 0`.
 * @post Mostra visualmente la disponibilità dei posti suddivisi per fila.
 */
void stampa_Posti_Disponibili(unsigned int array[], unsigned int n_posti) {
    if (array == NULL || n_posti == 0) {
        printf("\033[33mNessun posto disponibile.\033[0m\n");
        return;
    }

    int mappa[MAX_POSTI + 1] = {0};

    for (unsigned int i = 0; i < n_posti; i++) {
        if (array[i] > 0 && array[i] <= MAX_POSTI) {
            mappa[array[i]] = 1;
        }
    }

    printf("\n\033[36m=== MAPPA POSTI DISPONIBILI ===\033[0m\n");

    char fila = 'A';
    for (unsigned int i = 1; i <= MAX_POSTI; i += POSTI_PER_FILA) {
        printf("Fila %c  ", fila++);

        for (unsigned int j = 0; j < POSTI_PER_FILA && (i + j) <= MAX_POSTI; j++) {
            unsigned int posto = i + j;

            if (mappa[posto] == 1)
                printf("%2u", posto);
            else
                printf("\033[31m X\033[0m");  // posto occupato

            if (j < POSTI_PER_FILA - 1 && (i + j + 1) <= MAX_POSTI)
                printf(" | ");
        }
        printf("\n---------------------------------------\n");
    }
}

/**
 * @brief Chiede all'utente se ha bagagli da aggiungere e quale tipo.
 *
 * @return Codice della scelta effettuata: 0, 1 o 2.
 * @post La scelta viene validata.
 */
unsigned int Inserisci_Bagaglio() {
    unsigned int scelta;

    printf("\n\033[36mHai bagagli da aggiungere?\033[0m\n");
    printf("\033[37m0) No\033[0m\n");
    printf("\033[37m1) Bagaglio a mano (+10%%)\033[0m\n");
    printf("\033[37m2) Bagaglio da stiva (<10kg: +12%%, >10kg: +18%%)\033[0m\n");

    do {
        scelta = is_unsigned_int();

        if (scelta != 0 && scelta != 1 && scelta != 2)
            puts("\033[31mInput non valido. Riprova.\033[0m");

    } while (scelta != 0 && scelta != 1 && scelta != 2);

    return scelta;
}

/**
 * @brief Mostra tutte le prenotazioni effettuate.
 *
 * @param testa Puntatore alla lista dei passeggeri.
 * @return Numero totale di prenotazioni stampate.
 * @post Ogni prenotazione è visualizzata con i relativi dettagli.
 */
unsigned int stampa_Prenotazioni(passptr testa) {
    unsigned int count = 0;

    if (testa == NULL) {
        puts("\033[37mNessuna prenotazione disponibile.\033[0m");
        return 0;
    }

    printf("\n\033[36m=== ELENCO PRENOTAZIONI ===\033[0m\n");

    passptr tmp = testa;
    while (tmp != NULL) {
        printf("\nPrenotazione %u\n", ++count);
        printf("Nome: %s\n", estrai_Nome_Persona(tmp));
        printf("Cognome: %s\n", estrai_Cognome_Persona(tmp));

        date nascita = estrai_data_nascita(tmp);
        printf("Nascita: %02u/%02u/%04u\n",
               estrai_giorno_nascita(nascita),
               estrai_mese_nascita(nascita),
               estrai_anno_nascita(nascita));

        voloptr volo = estrai_indirizzo_biglietto(tmp);
        if (volo != NULL) {
            printf("Compagnia: %s\n", estrai_compagnia(volo));
            printf("Destinazione: %s\n", estrai_destinazione(volo));
            printf("Posto: %u\n", estrai_Id_Posto_Persona(tmp));
            printf("Prezzo pagato: %.2f EUR\n", estrai_prezzo_pagato(tmp));
        }

        tmp = estrai_Persona_Successiva(tmp);
    }

    return count;
}
/**
 * @brief Rimuove il carattere newline da una stringa acquisita con `fgets`.
 *
 * @param str Puntatore alla stringa da modificare.
 * @post Il terminatore '\n' viene sostituito con '\0', se presente.
 */
void rimuovi_newline(char* str) {
    if (str != NULL)
        str[strcspn(str, "\n")] = '\0';
}
