#ifndef CONTROLLI_H_INCLUDED
#define CONTROLLI_H_INCLUDED
#include <stdio.h>
#include <stdlib.h>
#include "Dati.h"

/**
 * @file Controlli.h
 * @brief Dichiarazioni per funzioni di validazione, acquisizione e controllo dati.
 *
 * Fornisce:
 * - Parser sicuri per input numerici e stringhe
 * - Validatori per età, data, destinazione e categoria
 * - Funzioni di supporto per la sicurezza dell’interazione utente
 *
 * @note Implementate in `Controlli.c`, servono tutti i moduli interattivi del programma.
 */

/**
 * @brief Controlla che l’input inserito sia un float valido.
 * @return Valore float acquisito.
 */
float is_float();

/**
 * @brief Controlla che l’input sia un intero senza segno valido.
 * @return Valore intero positivo acquisito.
 */
unsigned int is_unsigned_int();
/**
 * @brief Controlla che l’input sia un intero valido.
 * @return Valore intero acquisito.
 */
int is_int();

/**
 * @brief Verifica che una stringa sia composta solo da lettere.
 * @param str Stringa da analizzare.
 * @return 1 se la stringa è alfabetica, 0 altrimenti.
 */
unsigned int is_alpha_string(const char *str);

/**
 * @brief Acquisisce una stringa da input con validazione.
 * @param valore Buffer di destinazione.
 * @return Puntatore alla stringa acquisita.
 */
char* is_str(char* valore);

/**
 * @brief Converte una stringa in maiuscolo.
 * @param str Stringa da convertire.
 * @return Puntatore alla stringa modificata.
 */
char* converte_Stampatello(char* str);

/**
 * @brief Verifica se la scelta del volo è valida rispetto al numero totale.
 * @param trovati Numero totale di voli disponibili.
 * @param scelta Scelta dell’utente.
 * @return 1 se la scelta è errata, 0 se corretta.
 */
unsigned int controllo_Scelta_Volo(unsigned int trovati, unsigned int scelta);

/**
 * @brief Verifica se la destinazione inserita è valida.
 * @param str Stringa contenente la destinazione.
 * @return 0 se valida, 1 se non riconosciuta.
 */
int str_valida(const char* str);

/**
 * @brief Controlla se la data è valida secondo calendario gregoriano.
 * @param giorno Giorno da verificare.
 * @param mese Mese da verificare.
 * @param anno Anno da verificare.
 * @return 1 se valida, 0 altrimenti.
 */
unsigned int giorno_valido(unsigned int giorno, unsigned int mese, unsigned int anno);

/**
 * @brief Determina se l’età del passeggero è <14 o >=14 anni.
 * @param nascita Data di nascita.
 * @return 0 se <14 anni, 1 se >=14 anni, 2 se errore.
 */
unsigned int controllo_Eta(date nascita);

/**
 * @brief Verifica che la data rientri nei limiti imposti dal sistema.
 * @param giorno Giorno.
 * @param mese Mese.
 * @param anno Anno.
 * @return 0 se valida, valore indefinito altrimenti.
 */
int data_Valida(int giorno, int mese, int anno);

/**
 * @brief Visualizza tutte le prenotazioni esistenti.
 * @param testa_persone Puntatore alla testa della lista passeggeri.
 */
void Controlla_Prenotazioni(passptr* testa_persone);
#endif // CONTROLLI_H_INCLUDED
