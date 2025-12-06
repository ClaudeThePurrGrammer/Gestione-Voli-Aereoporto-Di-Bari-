#ifndef DATI_H_INCLUDED
#define DATI_H_INCLUDED

/**
 * @file Dati.h
 * @brief Header centrale per la gestione dei dati e strutture del sistema.
 *
 * Contiene le definizioni delle strutture dati fondamentali:
 * - `Persona` per gestire i passeggeri
 * - `Volo` per gestire i voli con attributi associati
 * - `DATA` e `ORARIO` come supporti modulari
 *
 * Include inoltre alias per i puntatori opachi, enumerazioni per compagnie e destinazioni,
 * e tutti i prototipi delle funzioni legate alla manipolazione e accesso dei dati.
 *
 * @note Utilizzato trasversalmente in tutto il progetto per separare le entità logiche
 *       dalla logica operativa.
 */

/**
 * @brief Numero totale dei voli disponibili generati nel sistema.
 */
#define Numero_Voli 30

/**
 * @brief Dimensione massima per stringhe relative a nome e compagnia.
 */
#define name_size 30

/**
 * @brief Dimensione massima per stringhe relative alla destinazione.
 */
#define dest_size 30

/**
 * @brief Elenco delle compagnie aeree supportate nel sistema.
 */
enum comp_list {
    RYANAIR,
    EASYJET,
    WIZZ_AIR,
    ITAIRWAYS,
    LUFTHANSA
};

/**
 * @brief Elenco delle destinazioni disponibili nel sistema.
 */
enum dest_list {
    MILANO,
    ROMA,
    SOFIA,
    BERLINO,
    LONDRA,
    BARCELLONA,
    MOSCA,
    PARIGI
};

/**
 * @brief Alias per un puntatore alla struttura Volo.
 */
typedef struct Volo* aereo;

/**
 * @brief Alias alternativo per un puntatore a Volo (più descrittivo).
 */
typedef aereo voloptr;

/**
 * @brief Alias per un puntatore alla struttura DATA (usata per date).
 */
typedef struct DATA* date;

/**
 * @brief Alias per un puntatore alla struttura ORARIO (usata per orari).
 */
typedef struct ORARIO* tempo;

/**
 * @brief Alias per un puntatore alla struttura Persona.
 */
typedef struct Persona* passeggero;

/**
 * @brief Alias alternativo per un puntatore a Persona.
 */
typedef passeggero passptr;
/**
 * @brief Genera una data casuale valida per un volo.
 *
 * La funzione alloca dinamicamente una struttura `date` e assegna giorno, mese e anno
 * tenendo conto delle regole del calendario, inclusi gli anni bisestili.
 * I valori vengono generati in modo pseudocasuale, con range limitato tra il 2025 e il 2028.
 *
 * @return date Puntatore alla struttura `DATA` contenente la data generata.
 */
date define_data();
/**
 * @brief Estrae la compagnia aerea associata a un volo.
 * @param[in] v Puntatore al volo.
 * @return Nome della compagnia come stringa.
 */
const char* estrai_compagnia(voloptr v);
/**
 * @brief Estrae la destinazione associata a un volo.
 * @param[in] v Puntatore al volo.
 * @return Nome della destinazione come stringa.
 */
const char* estrai_destinazione(voloptr v);

/**
 * @brief Estrae il numero di posti disponibili per un volo.
 * @param[in] v Puntatore al volo.
 * @return Numero di posti disponibili.
 */
unsigned int estrai_posti(voloptr v);
/**
 * @brief Estrae il prezzo del volo.
 * @param[in] v Puntatore al volo.
 * @return Prezzo del volo.
 */
float estrai_prezzo(voloptr v);

/**
 * @brief Estrae il giorno dalla data di un volo.
 * @param[in] v Puntatore al volo.
 * @return Giorno numerico.
 */
int estrai_giorno(voloptr v);
/**
 * @brief Estrae il mese dalla data di un volo.
 * @param[in] v Puntatore al volo.
 * @return Mese numerico.
 */
int estrai_mese(voloptr v);
/**
 * @brief Estrae l’anno dalla data di un volo.
 * @param[in] v Puntatore al volo.
 * @return Anno numerico.
 */
int estrai_anno(voloptr v);

/**
 * @brief Estrae il giorno di nascita da una struttura `date`.
 * @param[in] p Puntatore alla struttura `date`.
 * @return Giorno numerico.
 */
int estrai_giorno_nascita(date p);
/**
 * @brief Estrae il mese di nascita da una struttura `date`.
 * @param[in] p Puntatore alla struttura `date`.
 * @return Mese numerico.
 */
int estrai_mese_nascita(date p);
/**
 * @brief Estrae l’anno di nascita da una struttura `date`.
 * @param[in] p Puntatore alla struttura `date`.
 * @return Anno numerico.
 */
int estrai_anno_nascita(date p);
/**
 * @brief Estrae la data di nascita da una persona.
 * @param[in] p Puntatore al passeggero.
 * @return Puntatore alla struttura `date`.
 */
date estrai_data_nascita(passptr p);
/**
 * @brief Estrae la data di partenza da un volo.
 * @param[in] v Puntatore al volo.
 * @return Puntatore alla struttura `date`.
 */
date estrai_data(voloptr v);
/**
 * @brief Estrae l’orario (ora) di partenza da un volo.
 * @param[in] v Puntatore al volo.
 * @return Valore numerico dell’ora.
 */
int estrai_ora(voloptr v);
/**
 * @brief Estrae i minuti dell’orario di partenza.
 * @param[in] v Puntatore al volo.
 * @return Valore numerico dei minuti.
 */
int estrai_minuti(voloptr v);
/**
 * @brief Estrae la struttura orario di un volo.
 * @param[in] v Puntatore al volo.
 * @return Puntatore alla struttura orario.
 */
tempo estrai_orario(voloptr v);
/**
 * @brief Estrae il nome del passeggero.
 * @param[in] p Puntatore alla persona.
 * @return Stringa con il nome.
 */
const char* estrai_Nome_Persona(passptr p);
/**
 * @brief Estrae il cognome del passeggero.
 * @param[in] p Puntatore alla persona.
 * @return Stringa con il cognome.
 */
const char* estrai_Cognome_Persona(passptr p);
/**
 * @brief Genera una data di nascita valida inserita manualmente dall'utente.
 * @return date Puntatore alla struttura data allocata e compilata.
 */
 date define_Data_Nascita() ;
/**
 * @brief Estrae l’ID del posto assegnato a un passeggero.
 * @param[in] p Puntatore alla persona.
 * @return Numero del posto.
 */
unsigned int estrai_Id_Posto_Persona(passptr p);
/**
 * @brief Estrae il volo associato a un passeggero.
 * @param[in] p Puntatore alla persona.
 * @return Puntatore al volo.
 */
voloptr estrai_indirizzo_biglietto(passptr p);
/**
 * @brief Estrae il prezzo pagato dal passeggero.
 * @param[in] p Puntatore alla persona.
 * @return Valore del prezzo.
 */
float estrai_prezzo_pagato(passptr p);
/**
 * @brief Estrae la persona successiva nella lista passeggeri.
 * @param[in] v Puntatore alla persona corrente.
 * @return Puntatore alla persona successiva.
 */
passptr estrai_Persona_Successiva(passptr p);
/**
 * @brief Estrae il volo successivo nella lista dei voli.
 * @param[in] p Puntatore al volo corrente.
 * @return Puntatore al volo successivo.
 */
voloptr estrai_nodo_successivo(voloptr v);
/**
 * @brief Assegna il volo selezionato al passeggero.
 * @param[in,out] p Puntatore al passeggero.
 * @param[in] selezionato Puntatore al volo scelto.
 */
void assegna_biglietto(passptr p, voloptr selezionato);
/**
 * @brief Collega il volo `v` al volo successivo.
 * @param[in,out] v Puntatore al volo da collegare.
 * @param[in] successivo Puntatore al volo successivo.
 */
void assegna_nodo_successivo(voloptr v, voloptr successivo);
/**
 * @brief Crea una nuova struttura data con giorno, mese e anno.
 * @param[in] giorno Giorno numerico.
 * @param[in] mese Mese numerico.
 * @param[in] anno Anno numerico.
 * @return Puntatore alla nuova struttura `date`.
 */
date crea_Data(int giorno, int mese, int anno);
/**
 * @brief Confronta due date.
 * @param[in] d1 Prima data.
 * @param[in] d2 Seconda data.
 * @return -1 se d1 è precedente, 1 se è successiva, 0 se uguali.
 */
int confronta_Date(date d1, date d2);
/**
 * @brief Confronta due orari.
 * @param[in] t1 Primo orario.
 * @param[in] t2 Secondo orario.
 * @return -1 se t1 è precedente, 1 se è successivo, 0 se uguali.
 */
int confronta_orario(tempo t1, tempo t2);
/**
 * @brief Cancella un volo dalla lista prenotazioni.
 * @param[in,out] testa_persone Puntatore alla testa della lista passeggeri.
 * @return Lista aggiornata dopo la rimozione.
 */
passptr cancellaVolo(passptr *testa_persone);
/**
 * @brief Calcola l’incremento sul prezzo per bagagli aggiuntivi.
 * @param[in] p Puntatore alla persona.
 * @param[in] v Puntatore al volo.
 * @return Incremento del prezzo.
 */
float Bagaglio(passptr p, voloptr v);
/**
 * @brief Libera la memoria dinamica associata alla lista dei voli.
 *
 * La funzione scorre tutta la lista dei voli, liberando ogni nodo e le relative
 * strutture dinamiche (data, orario, array posti). Alla fine, imposta la testa a NULL.
 *
 * @param[in,out] testa Puntatore alla testa della lista voli.
 */
void libera_lista_voli(voloptr* testa);
/**
 * @brief Libera la memoria dinamica associata alla lista dei passeggeri.
 *
 * La funzione scorre la lista dei passeggeri, liberando ogni nodo e la relativa
 * data di nascita allocata. Alla fine, imposta la testa a NULL.
 *
 * @param[in,out] testa Puntatore alla testa della lista passeggeri.
 */
void libera_lista_passeggeri(passptr* testa);




#endif // DATI_H_INCLUDED
