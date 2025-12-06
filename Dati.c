#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "File.h"
#include "Funzioni.h"
#include "Dati.h"
#include "Controlli.h"
#include "Input-Output.h"

/**
 * @file Dati.c
 * @brief Implementazione delle funzioni di gestione delle strutture dati principali.
 *
 * Questo file contiene tutte le funzioni relative a:
 * - Generazione randomica di voli e passeggeri
 * - Allocazione dinamica delle strutture `Volo`, `Persona`, `DATA`, `ORARIO`
 * - Funzioni di estrazione, confronto e navigazione nelle liste
 * - Assegnazione dei posti e calcolo del prezzo finale
 * - Gestione completa delle prenotazioni e della memoria
 *
 * @note Le funzioni qui definite operano sulle strutture astratte descritte in `Dati.h`.
 */

// ===== STRUTTURE DATI =====

/**
 * @struct DATA
 * @brief Rappresenta una data del calendario (giorno, mese, anno).
 */
struct DATA {
    unsigned int giorno; /**< Giorno del mese (1–31). */
    unsigned int mese;   /**< Mese dell'anno (1–12). */
    unsigned int anno;   /**< Anno valido (es. 2025). */
};

/**
 * @struct ORARIO
 * @brief Rappresenta l'orario di partenza di un volo.
 */
struct ORARIO {
    unsigned int ora;    /**< Ora dell’orario (0–23). */
    unsigned int minuti; /**< Minuti dell’orario (0–59). */
};

/**
 * @struct Persona
 * @brief Rappresenta un passeggero con dati anagrafici e volo associato.
 */
struct Persona {
    char nome[name_size];             /**< Nome del passeggero. */
    char cognome[name_size];          /**< Cognome del passeggero. */
    date nascita;                     /**< Data di nascita (puntatore a `DATA`). */
    voloptr biglietto;                /**< Volo associato alla prenotazione. */
    unsigned int id_posto;            /**< Numero del posto assegnato. */
    float prezzo_Pagato;              /**< Prezzo finale pagato dal passeggero. */
    struct Persona *passptr;          /**< Collegamento al prossimo passeggero nella lista. */
};

/**
 * @struct Volo
 * @brief Rappresenta un volo aereo con informazioni dettagliate.
 */
struct Volo {
    char compagnia[name_size];         /**< Nome della compagnia aerea. */
    unsigned int n_posti;              /**< Numero di posti disponibili nel volo. */
    unsigned int* array_posti;         /**< Array dinamico dei posti disponibili. */
    char destinazione[dest_size];      /**< Destinazione del volo. */
    date data;                         /**< Data di partenza (puntatore a `DATA`). */
    tempo orario;                      /**< Orario di partenza (puntatore a `ORARIO`). */
    float prezzo;                      /**< Prezzo base del volo. */
    struct Volo *voloptr;              /**< Collegamento al volo successivo nella lista. */
};
// ==========================

/**
 * @brief Genera una data valida casuale per un volo.
 *
 * La funzione alloca dinamicamente una struttura `date` e assegna giorno, mese e anno
 * tenendo conto dei limiti del calendario (compresi anni bisestili).
 *
 * @return date Puntatore alla struttura `DATA` contenente la data generata.
 */

date define_data() {
    date x = (date)malloc(sizeof(struct DATA));
    if (x == NULL) {
        printf("\033[31mErrore di allocazione della memoria\033[0m\n");
        return NULL;
    }

    x->anno = 2025 + rand() % (2028 - 2025 + 1);
    x->mese = (rand() % 12) + 1;
    int date_flag = -1;

    // Logica per giorni validi in base al mese
    if (x->mese == 2 && x->anno % 4 != 0)         date_flag = 2;
    else if (x->mese == 2 && x->anno % 4 == 0)    date_flag = 3;
    else if (x->mese == 4 || x->mese == 6 || x->mese == 9 || x->mese == 11) date_flag = 1;
    else date_flag = 0;

    switch (date_flag) {
        case 0: x->giorno = (rand() % 31) + 1; break;
        case 1: x->giorno = (rand() % 30) + 1; break;
        case 2: x->giorno = (rand() % 28) + 1; break;
        case 3: x->giorno = (rand() % 29) + 1; break;
    }

    return x;
}

/**
 * @brief Calcola un prezzo casuale per un volo.
 *
 * Il prezzo è generato usando rand(), all'interno di un range prestabilito.
 *
 * @return float Prezzo generato casualmente per il volo.
 */
float define_prezzo() {
    float prezzo = 50.00 + rand() / (399.99 - 50.00 + 1.00);
    return prezzo;
}

/**
 * @brief Genera un orario casuale.
 *
 * Crea dinamicamente un oggetto `tempo` con valori validi per ora e minuti.
 *
 * @return tempo Puntatore alla struttura `ORARIO` allocata.
 */
tempo define_ora() {
    tempo x = (tempo)malloc(sizeof(struct ORARIO));
    x->ora = rand() % 24;
    x->minuti = rand() % 60;
    return x;
}
/**
 * @brief Genera un orario casuale.
 *
 * Crea dinamicamente un oggetto `tempo` con valori validi per ora e minuti.
 *
 * @return tempo Puntatore alla struttura `ORARIO` allocata.
 */
const char* define_compagnia(enum comp_list comp) {
    switch (comp) {
        case RYANAIR:    return "RYANAIR";
        case EASYJET:    return "EASYJET";
        case WIZZ_AIR:   return "WIZZ_AIR";
        case ITAIRWAYS:  return "ITAIRWAYS";
        case LUFTHANSA:  return "LUFTHANSA";
        default:         return "COMPAGNIA SCONOSCIUTA";
    }
}
/**
 * @brief Restituisce la destinazione testuale in base all'enum.
 *
 * Funzione che estrae una destinazione casuale in formato stringa.
 *
 * @param[in] dest Valore enumerato della destinazione.
 * @return const char* Nome della destinazione.
 */
const char* define_destinazione(enum dest_list dest) {
    switch (dest = rand() % 8) {
        case MILANO:       return "MILANO";
        case ROMA:         return "ROMA";
        case SOFIA:        return "SOFIA";
        case BERLINO:      return "BERLINO";
        case LONDRA:       return "LONDRA";
        case BARCELLONA:   return "BARCELLONA";
        case MOSCA:        return "MOSCA";
        case PARIGI:       return "PARIGI";
        default:           return "DESTINAZIONE SCONOSCIUTA";
    }
}
/**
 * @brief Genera casualmente il numero di posti disponibili per un volo.
 *
 * @return unsigned int Numero di posti (minimo 1, massimo 54).
 */

unsigned int define_posti()
{
    unsigned int posti = (rand() % 54) + 1 ;

    return posti;
}
/**
 * @brief Gestisce l'assegnazione del posto al passeggero.
 *
 * Include scelta manuale o automatica. Aggiorna array dei posti e prezzo.
 *
 * @param[in] v Puntatore al volo.
 * @param[in,out] p Puntatore al passeggero.
 * @return unsigned int Numero del posto assegnato.
 */

unsigned int define_Posto(voloptr v, passptr p) {
    unsigned int scelta = 0;

    if (v->array_posti == NULL) {
        printf("\033[31m[!] Errore nella generazione dei posti liberi.\033[0m\n");
        return 0;
    }


    switch (scelta_Assegna_Posto()) {
        case 1:
            scelta = assegna_Posto_Manuale(v->array_posti, v->n_posti);
            p->prezzo_Pagato = p->prezzo_Pagato + (0.07 * v->prezzo);
            printf("\033[33m[+7%%] Prezzo aggiornato: %.2f EUR\033[0m\n", p->prezzo_Pagato);
            break;
        case 2:
            scelta = assegna_Posto_Automatico(v->array_posti, v->n_posti);
            break;
    }

    printf("\n\033[32mPosto selezionato: %u\033[0m\n", scelta);

    // Aggiorna array e stampa
    rimuovi_Posto(v->array_posti, &(v->n_posti), scelta);
    stampa_Posti_Disponibili(v->array_posti, v->n_posti);

    return scelta;
}
/**
 * @brief Richiede l'inserimento del nome da parte dell'utente.
 *
 * Alloca dinamicamente una stringa e usa `fgets()` per acquisire l'input.
 * Rimuove il newline finale e restituisce il nome.
 *
 * @return char* Puntatore alla stringa contenente il nome.
 */
char* define_nome() {
    char* nome = (char*)malloc(name_size * sizeof(char));
    if (nome == NULL) {
        puts("\033[31m[!] Errore allocazione nome.\033[0m");
        return NULL;
    }

    printf("\nInserisci \033[36mnome\033[0m del passeggero: ");
    fgets(nome,name_size,stdin);
    rimuovi_newline(nome);
    return nome;
}
/**
 * @brief Richiede l'inserimento del cognome da parte dell'utente.
 *
 * Alloca dinamicamente una stringa, acquisisce input via `fgets()` e rimuove
 * il newline finale.
 *
 * @return char* Puntatore alla stringa contenente il cognome.
 */
char* define_cognome() {
    char* cognome = (char*)malloc(name_size * sizeof(char));
    if (cognome == NULL) {
        puts("\033[31m[!] Errore allocazione cognome.\033[0m");
        return NULL;
    }

    printf("Inserisci \033[36mcognome\033[0m del passeggero: ");
    fgets(cognome,name_size,stdin);
    rimuovi_newline(cognome);
    return cognome;
}
/**
 * @brief Richiede e valida la data di nascita inserita manualmente dall'utente.
 *
 * La funzione verifica giorno, mese e anno usando `is_int()` e controlla che
 * la data sia valida. In caso contrario, richiede nuovo inserimento.
 *
 * @return date Puntatore alla struttura `DATA` compilata e allocata.
 */
date define_Data_Nascita() {
    date nuova_data = (date)malloc(sizeof(struct DATA));
    if (nuova_data == NULL) {
        perror("\033[31mErrore allocazione data di nascita\033[0m");
        return NULL;
    }

    int giorno, mese, anno;
    int valida = 0;

    do {
        printf("\nInserisci \033[36mgiorno\033[0m di nascita (1-31): ");
        giorno = is_int();

        printf("Inserisci \033[36mmese\033[0m di nascita (1-12): ");
        mese = is_int();

        printf("Inserisci \033[36manno\033[0m di nascita (1900-2025): ");
        anno = is_int();

        if (data_Valida(giorno , mese , anno)==0) {
            valida = 1;
        } else {
            printf("\033[31m[!] Data non valida. Riprova.\033[0m\n");
        }

    } while (!valida);

    nuova_data->giorno = giorno;
    nuova_data->mese = mese;
    nuova_data->anno = anno;

    return nuova_data;
}
/**
 * @brief Estrae la compagnia dal volo.
 * @param[in] v Puntatore al volo.
 * @return Stringa contenente la compagnia.
 */
const char* estrai_compagnia(voloptr v) {
    return (v != NULL) ? v->compagnia : NULL;
}
/**
 * @brief Estrae la destinazione dal volo.
 * @param[in] v Puntatore al volo.
 * @return Stringa contenente la destinazione.
 */
const char* estrai_destinazione(voloptr v) {
    return (v != NULL) ? v->destinazione : NULL;
}
/**
 * @brief Estrae il numero di posti disponibili.
 * @param[in] v Puntatore al volo.
 * @return Numero di posti disponibili.
 */
unsigned int estrai_posti(voloptr v) {
    return (v != NULL) ? v->n_posti : 0;
}
/**
 * @brief Estrae il prezzo associato a un volo.
 *
 * Se il volo è valido, restituisce il prezzo memorizzato nel campo `prezzo`.
 *
 * @param[in] v Puntatore alla struttura del volo.
 * @return Prezzo del volo, o 0.0 se il volo è nullo.
 */
float estrai_prezzo(voloptr v) {
    return (v != NULL) ? v->prezzo : 0.0f;
}
/**
 * @brief Estrae il giorno dalla data del volo.
 *
 * @param[in] v Puntatore alla struttura del volo.
 * @return Giorno (1-31), o -1 se il volo o la data sono nulli.
 */
int estrai_giorno(voloptr v) {
    return (v != NULL && v->data != NULL) ? v->data->giorno : -1;
}
/**
 * @brief Estrae il mese dalla data del volo.
 *
 * @param[in] v Puntatore alla struttura del volo.
 * @return Mese (1-12), o -1 se il volo o la data sono nulli.
 */
int estrai_mese(voloptr v) {
    return (v != NULL && v->data != NULL) ? v->data->mese : -1;
}
/**
 * @brief Estrae l'anno dalla data del volo.
 *
 * @param[in] v Puntatore alla struttura del volo.
 * @return Anno valido (es. 2025), o -1 se la data è assente.
 */
int estrai_anno(voloptr v) {
    return (v != NULL && v->data != NULL) ? v->data->anno : -1;
}
/**
 * @brief Estrae la data completa del volo.
 *
 * @param[in] v Puntatore alla struttura del volo.
 * @return Puntatore alla struttura `date`, o NULL se non presente.
 */
date estrai_data(voloptr v) {
    return (v != NULL) ? v->data : NULL;
}
/**
 * @brief Estrae il giorno di nascita da una struttura `date`.
 *
 * @param[in] p Puntatore alla data.
 * @return Giorno numerico, o 0 se non valido.
 */

int estrai_giorno_nascita(date p) {
    return (p != NULL) ? p->giorno : 0;
}
/**
 * @brief Estrae il mese di nascita da una struttura `date`.
 *
 * @param[in] p Puntatore alla data.
 * @return Mese numerico, o 0 se non valido.
 */

int estrai_mese_nascita(date p) {
    return (p != NULL) ? p->mese : 0;
}
/**
 * @brief Estrae l’anno di nascita da una struttura `date`.
 *
 * @param[in] p Puntatore alla data.
 * @return Anno numerico, o 0 se non valido.
 */
int estrai_anno_nascita(date p) {
    return (p != NULL) ? p->anno : 0;
}
/**
 * @brief Estrae la data di nascita da una struttura Persona.
 *
 * @param[in] p Puntatore alla persona.
 * @return Puntatore alla struttura `date`, o NULL se non presente.
 */
date estrai_data_nascita(passptr p) {
    return (p != NULL) ? p->nascita : NULL;
}
/**
 * @brief Estrae l’orario di partenza (ora) del volo.
 *
 * @param[in] v Puntatore alla struttura del volo.
 * @return Ora (0–23), o -1 se l’orario non è definito.
 */
int estrai_ora(voloptr v) {
    return (v != NULL && v->orario != NULL) ? v->orario->ora : -1;
}
/**
 * @brief Estrae i minuti dell’orario di partenza.
 *
 * @param[in] v Puntatore al volo.
 * @return Minuti (0–59), o -1 se non disponibili.
 */

int estrai_minuti(voloptr v) {
    return (v != NULL && v->orario != NULL) ? v->orario->minuti : -1;
}
/**
 * @brief Estrae la struttura `tempo` (orario) del volo.
 *
 * @param[in] v Puntatore alla struttura del volo.
 * @return Puntatore alla struttura `ORARIO`, o NULL se non presente.
 */
tempo estrai_orario(voloptr v) {
    return (v != NULL) ? v->orario : NULL;
}
/**
 * @brief Estrae il nome del passeggero.
 *
 * @param[in] p Puntatore alla struttura Persona.
 * @return Stringa contenente il nome, o NULL se non definito.
 */
const char* estrai_Nome_Persona(passptr p) {
    return (p != NULL) ? p->nome : NULL;
}
/**
 * @brief Estrae il cognome del passeggero.
 *
 * @param[in] v Puntatore alla struttura Persona.
 * @return Stringa contenente il cognome, o NULL se non definito.
 */
const char* estrai_Cognome_Persona(passptr p) {
    return (p != NULL) ? p->cognome : NULL;
}
/**
 * @brief Estrae l’ID del posto assegnato a un passeggero.
 *
 * @param[in] v Puntatore alla struttura Persona.
 * @return Numero di posto assegnato, o 0 se non presente.
 */
unsigned int estrai_Id_Posto_Persona(passptr p) {
    return (p != NULL) ? p->id_posto : 0;
}
/**
 * @brief Estrae il volo associato al passeggero.
 *
 * @param[in] p Puntatore alla struttura Persona.
 * @return Puntatore al volo selezionato, o NULL se non presente.
 */
voloptr estrai_indirizzo_biglietto(passptr p) {
    return (p != NULL) ? p->biglietto : NULL;
}
/**
 * @brief Estrae il prezzo effettivamente pagato dal passeggero.
 *
 * @param[in] p Puntatore alla struttura Persona.
 * @return Prezzo pagato, o 0.0 se non valido.
 */
float estrai_prezzo_pagato(passptr p) {
    return (p != NULL) ? p->prezzo_Pagato : 0.0f;
}
/**
 * @brief Estrae il passeggero successivo nella lista.
 *
 * @param[in] v Puntatore al passeggero corrente.
 * @return Puntatore alla struttura Persona successiva, o NULL.
 */
passptr estrai_Persona_Successiva(passptr p) {
    return (p != NULL) ? p->passptr : NULL;
}
/**
 * @brief Estrae il volo successivo nella lista dei voli.
 *
 * @param[in] v Puntatore al volo corrente.
 * @return Puntatore al volo successivo, o NULL se fine lista.
 */
voloptr estrai_nodo_successivo(voloptr v) {
    return (v != NULL) ? v->voloptr : NULL;
}
/**
 * @brief Restituisce il volo corrente (identità).
 *
 * Funzione di utilità per ottenere il puntatore stesso, se non nullo.
 *
 * @param[in] v Puntatore al volo.
 * @return Puntatore al volo (se non NULL), altrimenti NULL.
 */
voloptr estrai_nodo_attuale(voloptr v) {
    return (v != NULL) ? v : NULL;
}
/**
 * @brief Assegna un volo a un passeggero.
 *
 * Imposta il campo `biglietto` del passeggero con il volo selezionato.
 *
 * @param[in,out] p Puntatore al passeggero.
 * @param[in] selezionato Puntatore al volo scelto.
 */
void assegna_biglietto(passptr p, voloptr selezionato) {
    if (p != NULL && selezionato != NULL) {
        p->biglietto = selezionato;   // memorizza indirizzo del volo
    }
}


// === Collega un volo al successivo nella lista ===
void assegna_nodo_successivo(voloptr v, voloptr successivo) {
    if (v != NULL) {
        v->voloptr = successivo;   // imposta il prossimo volo
    }
}
/**
 * @brief Genera e crea una lista di voli.
 *
 * Alloca dinamicamente nodi volo con dati casuali (compagnia, destinazione, data, orario, prezzo, posti).
 * Inserisce ogni nodo nella lista collegata mantenendo ordine di creazione.
 *
 * @param[out] tPtr Puntatore alla testa della lista voli.
 */
void CreaLista_Volo(voloptr *tPtr) {
    srand((unsigned int)time(NULL));

    for (int i = 0; i < Numero_Voli; i++) {
        enum comp_list comp = rand() % 5;
        enum dest_list dest = rand() % 8;

        voloptr nuovoPtr, precPtr, corrPtr;
        precPtr = NULL;
        corrPtr = *tPtr;

        nuovoPtr = (voloptr)malloc(sizeof(struct Volo));
        if (nuovoPtr != NULL) {
            // == Assegna dati al volo ==
            strcpy(nuovoPtr->compagnia, define_compagnia(comp));
            strcpy(nuovoPtr->destinazione, define_destinazione(dest));
            nuovoPtr->data = define_data();
            nuovoPtr->orario = define_ora();
            nuovoPtr->prezzo = define_prezzo();
            nuovoPtr->n_posti = define_posti();
            nuovoPtr->array_posti = genera_Posti_Liberi(nuovoPtr->n_posti);

            nuovoPtr->voloptr = NULL;

            // Inserimento in lista
            while (corrPtr != NULL) {
                precPtr = corrPtr;
                corrPtr = corrPtr->voloptr;
            }

            if (precPtr == NULL) {
                nuovoPtr->voloptr = *tPtr;
                *tPtr = nuovoPtr;
            } else {
                precPtr->voloptr = nuovoPtr;
                nuovoPtr->voloptr = corrPtr;
            }

        } else {
            puts("\033[31m[!] ERRORE: Mancanza di memoria.\033[0m");
        }
    }
}
/**
 * @brief Crea una nuova struttura `DATA` con giorno, mese e anno.
 *
 * Alloca memoria e imposta i valori forniti manualmente.
 *
 * @param[in] giorno Giorno (1–31).
 * @param[in] mese Mese (1–12).
 * @param[in] anno Anno (1900–2025).
 * @return Puntatore alla nuova struttura `date`.
 */
date crea_Data(int giorno, int mese, int anno) {
    date nuova_data = (date)malloc(sizeof(struct DATA));
    if (nuova_data != NULL) {
        nuova_data->giorno = giorno;
        nuova_data->mese = mese;
        nuova_data->anno = anno;
    }
    return nuova_data;
}
/**
 * @brief Confronta due date in ordine cronologico.
 *
 * Verifica l’ordine tra due strutture `date` comparando anno, mese e giorno.
 *
 * @param[in] d1 Prima data.
 * @param[in] d2 Seconda data.
 * @return -1 se d1 < d2, 1 se d1 > d2, 0 se uguali.
 */
int confronta_Date(date d1, date d2) {
    if (d1->anno != d2->anno)
        return (d1->anno < d2->anno) ? -1 : 1;

    if (d1->mese != d2->mese)
        return (d1->mese < d2->mese) ? -1 : 1;

    if (d1->giorno != d2->giorno)
        return (d1->giorno < d2->giorno) ? -1 : 1;

    return 0; // date uguali
}
/**
 * @brief Confronta due orari.
 *
 * Ordina due strutture `tempo` secondo ora e minuti.
 *
 * @param[in] t1 Primo orario.
 * @param[in] t2 Secondo orario.
 * @return -1 se t1 < t2, 1 se t1 > t2, 0 se uguali.
 */
int confronta_orario(tempo t1, tempo t2) {
    if (t1->ora != t2->ora)
        return (t1->ora < t2->ora) ? -1 : 1;

    if (t1->minuti != t2->minuti)
        return (t1->minuti < t2->minuti) ? -1 : 1;

    return 0; // orari uguali
}
/**
 * @brief Crea e inserisce un nodo passeggero nella lista.
 *
 * Raccoglie nome, cognome, data di nascita, assegna posto e calcola prezzo.
 * Inserisce il passeggero in coda alla lista.
 *
 * @param[out] tPtr Puntatore alla testa della lista passeggeri.
 * @param[in] v Volo selezionato.
 * @param[in] postiCasuali Array di posti liberi.
 * @param[in] lunghezzaPostiCausali Numero di posti totali.
 */
void Crea_Nodo_Persona(passptr* tPtr, voloptr v, int postiCasuali[], int lunghezzaPostiCausali) {

    passptr nuovoPtr = (passptr)malloc(sizeof(struct Persona));
    if (nuovoPtr == NULL) {
        puts("\033[31mERROR: Mancanza di memoria.\033[0m");
        return;
    }

    nuovoPtr->biglietto = v;


    char* temp_nome = define_nome();
    char* temp_cognome = define_cognome();
    if (!temp_nome || !temp_cognome) {
        puts("\033[31mErrore: impossibile creare passeggero.\033[0m");
        free(nuovoPtr);
        return;
    }

    strcpy(nuovoPtr->nome, temp_nome);
    strcpy(nuovoPtr->cognome, temp_cognome);
    free(temp_nome);
    free(temp_cognome);


    nuovoPtr->nascita = define_Data_Nascita();


    int esito_Eta;
    do {
        esito_Eta = controllo_Eta(nuovoPtr->nascita);
        switch (esito_Eta) {
            case 0: {
                float scontato = v->prezzo * 0.75f;
                printf("\033[33mPrezzo scontato 25%%: %.2f EUR\033[0m\n", scontato);
                nuovoPtr->prezzo_Pagato = scontato;
                break;
            }
            case 1:
                nuovoPtr->prezzo_Pagato = v->prezzo;
                printf("\033[32mPrezzo: %.2f EUR\033[0m\n", nuovoPtr->prezzo_Pagato);
                break;
            case 2:
                puts("\033[31mData non valida, reinserisci.\033[0m");
                if (nuovoPtr->nascita != NULL) free(nuovoPtr->nascita);
                nuovoPtr->nascita = define_Data_Nascita();
                break;
        }
    } while (esito_Eta == 2);


    nuovoPtr->id_posto = define_Posto(v, nuovoPtr);
    nuovoPtr->prezzo_Pagato += Bagaglio(nuovoPtr , v);
    printf(" %0.2f\n" , nuovoPtr->prezzo_Pagato);



    nuovoPtr->passptr = NULL;
    if (*tPtr == NULL) {
        *tPtr = nuovoPtr;
    } else {
        passptr corrPtr = *tPtr;
        while (corrPtr->passptr != NULL)
            corrPtr = corrPtr->passptr;
        corrPtr->passptr = nuovoPtr;
    }
}
/**
 * @brief Calcola incremento di prezzo in base al bagaglio scelto.
 *
 * Determina la maggiorazione in base a bagaglio a mano o da stiva.
 * Restituisce l’incremento da sommare al prezzo.
 *
 * @param[in] p Puntatore al passeggero.
 * @param[in] v Puntatore al volo.
 * @return float Incremento di prezzo.
 */
float Bagaglio(passptr p, voloptr v) {
    float incremento = 0 ;
    switch (Inserisci_Bagaglio()) {
        case 0:
            printf("\nNessun incremento di prezzo.\n");
            return incremento ;

        case 1: {
            incremento = calcolo_Bagaglio_A_Mano(v->prezzo);
            printf("Il prezzo modificato e' :  ");
            return incremento ;
        }

        case 2: {
            incremento = calcolo_Bagaglio_Da_Stiva(v->prezzo);
            printf("Il prezzo modificato e'  :  ");
            return incremento ;

        }
        default : return incremento ;
    }
}
/**
 * @brief Cancella una prenotazione selezionata dall’utente.
 *
 * Rimuove un nodo passeggero dalla lista e reinserisce il posto nel volo.
 * Aggiorna il file delle prenotazioni.
 *
 * @param[in,out] testa_persone Puntatore alla testa della lista passeggeri.
 * @return Lista aggiornata dopo rimozione.
 */
passptr cancellaVolo(passptr* testa_persone) {
    if (testa_persone == NULL || *testa_persone == NULL) {
        puts("\n\033[33mNessun passeggero da visualizzare.\033[0m\n");
        return *testa_persone;
    }

    unsigned int numeroBiglietti = stampa_Prenotazioni(*testa_persone);
    printf("\n\033[36mTotale biglietti: %u\033[0m\n", numeroBiglietti);
    printf("Quale prenotazione vuoi eliminare: ");

    unsigned int Scelta = is_unsigned_int();
    if (Scelta < 1 || Scelta > numeroBiglietti) {
        printf("\033[31mScelta %u non valida (1–%u)\033[0m\n", Scelta, numeroBiglietti);
        return *testa_persone;
    }

    passptr tmp = *testa_persone;
    passptr prec = NULL;

    // Navigazione fino al nodo da eliminare
    for (unsigned int i = 1; i < Scelta; i++) {
        prec = tmp;
        tmp = estrai_Persona_Successiva(tmp);
    }

    if (tmp != NULL) {
        voloptr rif = estrai_indirizzo_biglietto(tmp);

        if (rif != NULL) {
            reinserisci_posto_ordinato(rif->array_posti, &(rif->n_posti), tmp->id_posto);
            tmp->biglietto = NULL;
        }

        if (prec == NULL)
            *testa_persone = tmp->passptr;
        else
            prec->passptr = tmp->passptr;

        free(tmp);

        pulisci_file_persone();
        Scrivi_Persone_File_Testo(*testa_persone, rif);

        puts("\033[32mPrenotazione eliminata. Posto reso disponibile.\033[0m");
    }

    return *testa_persone;
}
/**
 * @brief Libera la memoria occupata dalla lista dei voli.
 *
 * Rimuove ogni nodo volo, inclusi data, orario e array posti allocati.
 *
 * @param[in,out] testa Puntatore alla testa della lista voli.
 */
void libera_lista_voli(voloptr* testa) {
    voloptr corrente = *testa;
    while (corrente != NULL) {
        voloptr temp = corrente;
        corrente = corrente->voloptr;

        if (temp->data) free(temp->data);
        if (temp->orario) free(temp->orario);
        if (temp->array_posti) free(temp->array_posti);
        free(temp);
    }
    *testa = NULL;
}
/**
 * @brief Libera la memoria occupata dalla lista dei passeggeri.
 *
 * Rimuove ogni nodo persona e la rispettiva data di nascita allocata.
 *
 * @param[in,out] testa Puntatore alla testa della lista passeggeri.
 */
void libera_lista_passeggeri(passptr* testa) {
    passptr corrente = *testa;
    while (corrente != NULL) {
        passptr temp = corrente;
        corrente = corrente->passptr;

        if (temp->nascita) free(temp->nascita);
        free(temp);
    }
    *testa = NULL;
}
