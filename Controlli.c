#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "Dati.h"

/**
 * @file Controlli.c
 * @brief Implementazione delle funzioni di verifica, input e validazione dati.
 *
 * Funzioni incluse:
 * - Controllo formale su date, stringhe e tipi numerici
 * - Verifica dell’età e assegnazione categoria passeggero
 * - Controllo su duplicati e limiti logici
 *
 * @note Essenziale per evitare crash e gestire input non validi.
 */


/**
 * @brief Acquisisce un valore float dall'input utente, verificandone la correttezza.
 *
 * @return Il valore float validato.
 *
 * @post In caso di errore, viene richiesto un nuovo input.
 */
float is_float() {
    int controllo;
    char extra;
    float variabile;

    while (1) {
        controllo = scanf("%f%c", &variabile, &extra);
        if (controllo == 2 && extra == '\n')
            return variabile;
        else {
            puts("\033[31mERROR: Input non valido, riprova.\033[0m\n");
            clear_input_buffer();
            printf("Nuovo inserimento: ");
            return is_float();
        }
    }
    return variabile;
}

/**
 * @brief Acquisisce un intero positivo dall'utente, verificandone la validità.
 *
 * @return Valore intero positivo inserito.
 *
 * @post In caso di input errato, viene richiesta una nuova immissione.
 */
unsigned int is_unsigned_int() {
    int controllo;
    char extra;
    unsigned int variabile;

    while (1) {
        controllo = scanf("%u%c", &variabile, &extra);
        if (controllo == 2 && extra == '\n')
            return variabile;
        else {
            puts("\033[31mERROR: Input non valido, riprova.\033[0m\n");
            clear_input_buffer();
            printf("Nuovo inserimento: ");
            return is_unsigned_int();
        }
    }
    return variabile;
}

/**
 * @brief Acquisisce un intero (non necessariamente positivo) dall'utente con controllo.
 *
 * @return Valore intero inserito.
 *
 * @post Se l’input non è valido, viene ripetuta l’acquisizione.
 */
int is_int() {
    int controllo;
    char extra;
    int variabile;

    while (1) {
        controllo = scanf("%u%c", &variabile, &extra);  // usa %u per compatibilità
        if (controllo == 2 && extra == '\n')
            return variabile;
        else {
            puts("\033[31mERROR: Input non valido, riprova.\033[0m\n");
            clear_input_buffer();
            printf("Nuovo inserimento: ");
            return is_int();
        }
    }
    return variabile;
}

/**
 * @brief Verifica se una stringa contiene solo lettere dell'alfabeto.
 *
 * @param str Stringa da analizzare.
 * @return 1 se la stringa è alfabetica, 0 altrimenti.
 */
unsigned int is_alpha_string(const char *str) {
    while (*str) {
        if (!isalpha((unsigned char)*str))
            return 0;
        str++;
    }
    return 1;
}

/**
 * @brief Acquisisce una stringa valida dall’utente con controllo.
 *
 * @param valore Puntatore a buffer stringa.
 * @return Puntatore alla stringa acquisita.
 *
 * @pre Il buffer `valore` deve essere allocato.
 * @post La stringa viene salvata in `valore`.
 */
char* is_str(char* valore) {

    char is_space;
    if (valore == NULL) return 0 ;

    int controllo = scanf("%s", valore);
    is_space=getchar();

    if (controllo != 1 || is_space !='\n') {
            puts("\033[31mERROR: Input non valido, riprova.\033[0m\n");
            clear_input_buffer();
            printf("Nuovo inserimento: ");
        return is_str(valore);
    }

    return valore;
}

/**
 * @brief Converte una stringa in stampatello (maiuscolo).
 *
 * @param str Stringa da convertire.
 * @return Puntatore alla stringa convertita.
 *
 * @note Modifica in-place il contenuto della stringa.
 */
char* converte_Stampatello(char* str) {
    for (int i = 0; str[i] != '\0'; i++)
        str[i] = toupper((unsigned char)str[i]);
    return str;
}


/**
 * @brief Verifica se la scelta del volo è valida in base ai voli disponibili.
 *
 * @param trovati Numero totale di voli filtrati.
 * @param scelta Numero scelto dall’utente.
 * @return 1 se la scelta è errata, altrimenti 0.
 */
unsigned int controllo_Scelta_Volo(unsigned int trovati, unsigned int scelta) {
    unsigned int flag = 0;
    if (scelta > trovati || (int)scelta < 0) {
        flag = 1;
        printf("\033[31mNumero volo %u non valido.\033[0m\n", scelta);
    }
    return flag;
}

/**
 * @brief Controlla se la destinazione è tra quelle disponibili.
 *
 * @param str Destinazione inserita.
 * @return 0 se valida, 1 altrimenti.
 */
int str_valida(const char* str) {
    if (strcmp(str, "MILANO") == 0 ||
        strcmp(str, "ROMA") == 0 ||
        strcmp(str, "SOFIA") == 0 ||
        strcmp(str, "BERLINO") == 0 ||
        strcmp(str, "LONDRA") == 0 ||
        strcmp(str, "BARCELLONA") == 0 ||
        strcmp(str, "MOSCA") == 0 ||
        strcmp(str, "PARIGI") == 0)
        return 0;

    return 1;
}

/**
 * @brief Verifica se un valore è già presente nell'array.
 *
 * @param array Array in cui cercare.
 * @param lunghezza Numero di elementi nell'array.
 * @param valore Valore da verificare.
 * @return 1 se il valore è presente, 0 se è unico.
 *
 * @pre L'array deve essere valido e contenere almeno `lunghezza` elementi.
 * @post La funzione restituisce un flag booleano che indica se il valore è duplicato.
 *
 * @note Utile per evitare duplicati nella generazione dei posti liberi.
 */
unsigned int gia_Presente(unsigned int array[], int lunghezza, unsigned int valore) {
    for (int i = 0; i < lunghezza; i++) {
        if (array[i] == valore) {
            return 1;  // Trovato un duplicato
        }
    }
    return 0;  // Valore unico
}

/**
 * @brief Verifica se la data è valida in base al calendario gregoriano.
 *
 * @param giorno Giorno da controllare.
 * @param mese Mese da controllare.
 * @param anno Anno da controllare.
 * @return 1 se la data è valida, 0 altrimenti.
 */
 unsigned int giorno_valido(unsigned int giorno, unsigned int mese, unsigned int anno) {
    int giorni_per_mese[] = { 0, 31, 28, 31, 30, 31, 30,
                              31, 31, 30, 31, 30, 31 };

    if (mese == 2 && ((anno % 4 == 0 && anno % 100 != 0) || (anno % 400 == 0)))
        giorni_per_mese[2] = 29;

    if (mese < 1 || mese > 12)
        return 0;

    if (giorno < 1 || giorno > giorni_per_mese[mese])
        return 0;

    return 1;
}

/**
 * @brief Determina la categoria d’età dell’utente in base alla data di nascita.
 *
 * @param nascita Puntatore alla data di nascita.
 * @return 0 se <14 anni, 1 se >=14 anni, 2 se data non valida.
 */
unsigned int controllo_Eta(date nascita) {
    if (nascita == NULL)
        return 2;

    time_t t = time(NULL);
    struct tm* oggi = localtime(&t);

    int anno_corrente = oggi->tm_year + 1900;
    int mese_corrente = oggi->tm_mon + 1;
    int giorno_corrente = oggi->tm_mday;

    unsigned int giorno = estrai_giorno_nascita(nascita);
    unsigned int mese = estrai_mese_nascita(nascita);
    unsigned int anno = estrai_anno_nascita(nascita);

    if (!giorno_valido(giorno, mese, anno))
        return 2;

    if (anno < (anno_corrente - 120) || anno > anno_corrente)
        return 2;

    if (anno == anno_corrente) {
        if (mese > mese_corrente || (mese == mese_corrente && giorno > giorno_corrente))
            return 2;
    }

    int eta = anno_corrente - anno;
    if (mese > mese_corrente || (mese == mese_corrente && giorno > giorno_corrente))
        eta--;

    if (eta < 0 || eta > 120)
        return 2;

    return (eta < 14) ? 0 : 1;
}

/**
 * @brief Controlla i limiti formali di una data.
 *
 * @param giorno Giorno.
 * @param mese Mese.
 * @param anno Anno.
 * @return 0 se la data rispetta i limiti, altrimenti valore indefinito.
 */
int data_Valida (int giorno , int mese  , int anno ){

    if(giorno >= 1 && giorno <= 31 &&
            mese >= 1 && mese <= 12 &&
            anno >= 1900 && anno <= 2025)
    return 0 ;
}

/**
 * @brief Stampa tutte le prenotazioni attualmente salvate.
 *
 * @param testa_persone Puntatore alla lista dei passeggeri.
 * @post Viene visualizzato l’elenco con dettagli.
 */
void Controlla_Prenotazioni(passptr* testa_persone) {

    if (testa_persone == NULL || *testa_persone == NULL) {
        puts("\n\033[33mNessuna prenotazione da visualizzare.\033[0m\n");
        return;
    }

    stampa_Prenotazioni(*testa_persone);
}
