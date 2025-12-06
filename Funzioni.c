#include <stdio.h>
#include<time.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include "Funzioni.h"
#include "Dati.h"
#include "Input-Output.h"
#include "Controlli.h"
#include "File.h"
#define POSTI_PER_FILA 6
#define MAX_POSTI 54

/**
 * @file Funzioni.c
 * @brief Implementazione delle logiche interattive e operative del sistema.
 *
 * Contiene:
 * - Il menu principale e tutte le sue diramazioni
 * - La ricerca voli per destinazione
 * - I filtri secondari per compagnia e prezzo
 * - Il sistema di prenotazione con input multipli
 * - Ordinamento dei voli per data e orario
 *
 * @note Lavora in sinergia con moduli di supporto: `Dati`, `Controlli`, `Input-Output`.
 */

/**
 * @brief Mostra il menu principale e gestisce le operazioni selezionate dall’utente.
 * @param[in] testa Puntatore alla lista dei voli disponibili.
 * @param[in] testa_persone Puntatore alla lista dei passeggeri.
 * @return Lista aggiornata dei passeggeri.
 */
passptr menu(voloptr testa, passptr testa_persone) {
    unsigned int scelta = 0;

    do {
        stampa_menu_principale();
        scelta = is_unsigned_int();

        switch (scelta) {
            case 1: {
                printf("\n\033[32mRicerca volo per destinazione\033[0m\n");
                char* valore = scelta_destinazione();              // input città
                testa_persone = Ricerca(valore, testa, testa_persone); // esegue ricerca
                free(valore);
                break;
            }

            case 2: {
                testa_persone = cancellaVolo(&testa_persone);                      // mostra biglietti
                break;
            }

            case 3: {
                Controlla_Prenotazioni(&testa_persone);
                pulisci_schermo();
                break;
            }

            case 4: {
                puts("\n\033[33m[*] Chiusura programma...\033[0m\n");
                break;
            }

            default: {
                puts("\033[31mERROR: Scelta non valida.\033[0m");
                pulisci_schermo();
                return menu(testa, testa_persone); // restart
            }
        }
    } while (scelta != 4);

    return testa_persone; // restituisce la testa aggiornata
}

/**
 * @brief Ricerca i voli in base alla destinazione inserita.
 * @param[in] destinazione Stringa della destinazione da cercare.
 * @param[in] testa Lista dei voli disponibili.
 * @param[in] testa_persone Lista dei passeggeri.
 * @return Lista aggiornata dei passeggeri dopo eventuale prenotazione o filtro.
 */
passptr Ricerca(const char* destinazione, voloptr testa, passptr testa_persone) {
    unsigned int trovati = 0;
    voloptr tmp = testa;
    voloptr array_filtrati[Numero_Voli];

    // === Scansione voli ===
    while (tmp != NULL) {
        if (strcmp(estrai_destinazione(tmp), destinazione) == 0) {
            printf("\n\033[36m--- Volo %u ---\033[0m\n", trovati + 1);
            stampaVolo(tmp);
            array_filtrati[trovati] = tmp;
            trovati++;
        }
        tmp = estrai_nodo_successivo(tmp);
    }

    // === Nessun volo trovato ===
    if (trovati == 0) {
        printf("\033[33mNessun volo per \"%s\"\033[0m\n", destinazione);
        char* risp = malloc(10);
        if (!risp) return testa_persone;

        do {
            printf("Vuoi cercare altro? (SI/NO): ");
            risp = is_str(risp);
            converte_Stampatello(risp);

            if (strcmp(risp, "SI") == 0) {
                free(risp);
                char* nuova = scelta_destinazione();
                testa_persone = Ricerca(nuova, testa, testa_persone);
                free(nuova);
                return testa_persone;
            } else if (strcmp(risp, "NO") == 0) {
                break;
            } else {
                invalid_Input();
            }
        } while (strcmp(risp, "NO") != 0);

        free(risp);
    }

    // === Voli trovati ===
    else {
        printf("\nVuoi filtrare ulteriormente?\n");
        char* risp = malloc(10);
        if (!risp) return testa_persone;

        do {
            printf("(SI/NO): ");
            risp = is_str(risp);
            converte_Stampatello(risp);

            if (strcmp(risp, "SI") == 0) {
                free(risp);
                testa_persone = menu_Sottoricerca(testa, testa_persone, destinazione);
                return testa_persone;
            } else if (strcmp(risp, "NO") == 0) {
                testa_persone = Prenota_Volo(array_filtrati, testa_persone, trovati);
                Scrivi_Voli_File_Testo(testa);
                break;
            } else {
                invalid_Input();
            }
        } while (strcmp(risp, "NO") != 0);

        free(risp);
    }

    return testa_persone;
}

/**
 * @brief Ordina la lista dei voli per data e orario in modo crescente.
 * @param[in] testa Lista dei voli non ordinata.
 * @return Lista dei voli ordinata.
 * @note Utilizza algoritmo Insertion Sort combinato con confronto tra date e orari.
 */
voloptr Insertion_Sort_Data(voloptr testa) {
    voloptr ordinata = NULL;

    while (testa != NULL) {
        voloptr tmp = testa;
        testa = estrai_nodo_successivo(testa);

        if (ordinata == NULL) {
            assegna_nodo_successivo(tmp, NULL);
            ordinata = tmp;
        } else {
            voloptr cerca = ordinata;
            voloptr precedente = NULL;

            // Scorri ordinata finché la data è minore, o se uguale controlla anche orario
            while (cerca != NULL &&
                  (confronta_Date(estrai_data(tmp), estrai_data(cerca)) > 0 ||
                   (confronta_Date(estrai_data(tmp), estrai_data(cerca)) == 0 &&
                    confronta_orario(estrai_orario(tmp), estrai_orario(cerca)) > 0))) {
                precedente = cerca;
                cerca = estrai_nodo_successivo(cerca);
            }

            if (precedente == NULL) {
                assegna_nodo_successivo(tmp, ordinata);
                ordinata = tmp;
            } else {
                assegna_nodo_successivo(tmp, estrai_nodo_successivo(precedente));
                assegna_nodo_successivo(precedente, tmp);
            }
        }
    }

    return ordinata;
}


/**
 * @brief Mostra il menu secondario per applicare filtri alla ricerca di voli.
 * @param[in] testa Puntatore alla lista dei voli disponibili.
 * @param[in] p Puntatore alla lista dei passeggeri.
 * @param[in] dest_fissa Destinazione fissata dalla ricerca precedente.
 * @return Lista aggiornata dei passeggeri dopo il filtro.
 */
passptr menu_Sottoricerca(voloptr testa, passptr p, const char* dest_fissa) {
    int risposta;
    char* scelta_Comp = malloc(name_size * sizeof(char));
    if (!scelta_Comp) {
        puts("\033[31mErrore allocazione memoria per scelta compagnia.\033[0m");
    }

    float prezzo;

    stampa_filtri_ricerca();
    risposta = is_int();

    switch (risposta) {
        case 1:
            printf("\n\033[37mInserisci compagnia:\033[0m ");
            scelta_Comp = is_str(scelta_Comp);
            converte_Stampatello(scelta_Comp);
            p = cerca_Per_Compagnia(testa, p, scelta_Comp, dest_fissa);
            break;

        case 2:
            printf("\n\033[37mInserisci prezzo massimo:\033[0m ");
            prezzo = is_float();
            p = cerca_Per_Prezzo(testa, p, prezzo, dest_fissa);
            break;

        case 3:
            printf("\n\033[37mInserisci compagnia:\033[0m ");
            scelta_Comp = is_str(scelta_Comp);
            converte_Stampatello(scelta_Comp);
            printf("\033[37mInserisci prezzo massimo:\033[0m ");
            prezzo = is_float();
            p = cerca_Per_Entrambe(testa, p, prezzo, scelta_Comp, dest_fissa);
            break;

        default:
            puts("\033[31mScelta non valida.\033[0m");
            return menu_Sottoricerca(testa, p, dest_fissa);
    }

    return p;
}

/**
 * @brief Filtra la lista dei voli per compagnia e destinazione.
 * @param[in] testa Lista dei voli disponibili.
 * @param[in] p Lista dei passeggeri.
 * @param[in] target Nome della compagnia da cercare.
 * @param[in] dest Destinazione da mantenere fissa.
 * @return Lista aggiornata dei passeggeri dopo prenotazione.
 */
passptr cerca_Per_Compagnia(voloptr testa, passptr p, const char* target, const char* dest) {
    int trovati = 0;
    voloptr tmp = testa;
    voloptr array_filtrati[Numero_Voli];

    while (tmp != NULL) {
        if (strcmp(estrai_compagnia(tmp), target) == 0 &&
            strcmp(estrai_destinazione(tmp), dest) == 0) {
            printf("\n\033[36m--- Volo %u ---\033[0m\n", trovati + 1);
            stampaVolo(tmp);
            array_filtrati[trovati] = tmp;
            trovati++;
        }
        tmp = estrai_nodo_successivo(tmp);
    }

    if (trovati == 0) {
        printf("\033[37mNessun volo trovato per la compagnia \"%s\"\033[0m\n", target);
    } else {
        p = Prenota_Volo(array_filtrati, p, trovati);
        Scrivi_Voli_File_Testo(testa);
    }

    return p;
}

/**
 * @brief Filtra la lista dei voli per prezzo massimo e destinazione.
 * @param[in] testa Lista dei voli disponibili.
 * @param[in] p Lista dei passeggeri.
 * @param[in] prezzo_max Prezzo massimo accettabile.
 * @param[in] dest Destinazione fissa.
 * @return Lista aggiornata dei passeggeri.
 */
passptr cerca_Per_Prezzo(voloptr testa, passptr p, float prezzo_max, const char* dest) {
    int trovati = 0;
    voloptr tmp = testa;
    voloptr array_filtrati[Numero_Voli];

    while (tmp != NULL) {
        if (estrai_prezzo(tmp) <= prezzo_max &&
            strcmp(estrai_destinazione(tmp), dest) == 0) {
            printf("\n\033[36m--- Volo %u ---\033[0m\n", trovati + 1);
            stampaVolo(tmp);
            array_filtrati[trovati] = tmp;
            trovati++;
        }
        tmp = estrai_nodo_successivo(tmp);
    }

    if (trovati == 0) {
        printf("\033[37mNessun volo entro %.2f EUR.\033[0m\n", prezzo_max);
    } else {
        p = Prenota_Volo(array_filtrati, p, trovati);
        Scrivi_Voli_File_Testo(testa);
    }

    return p;
}

/**
 * @brief Filtra i voli che rispettano compagnia, prezzo massimo e destinazione.
 * @param[in] testa Lista dei voli disponibili.
 * @param[in] p Lista dei passeggeri.
 * @param[in] prezzo_max Prezzo massimo accettabile.
 * @param[in] target Nome della compagnia.
 * @param[in] dest Destinazione fissa.
 * @return Lista aggiornata dei passeggeri.
 */
passptr cerca_Per_Entrambe(voloptr testa, passptr p, float prezzo_max, const char* target, const char* dest) {
    int trovati = 0;
    voloptr tmp = testa;
    voloptr array_filtrati[Numero_Voli];

    while (tmp != NULL) {
        if (estrai_prezzo(tmp) <= prezzo_max &&
            strcmp(estrai_compagnia(tmp), target) == 0 &&
            strcmp(estrai_destinazione(tmp), dest) == 0) {
            printf("\n\033[36m--- Volo %u ---\033[0m\n", trovati + 1);
            stampaVolo(tmp);
            array_filtrati[trovati] = tmp;
            trovati++;
        }
        tmp = estrai_nodo_successivo(tmp);
    }

    if (trovati == 0) {
        printf("\033[37mNessun volo per compagnia \"%s\" entro %.2f EUR.\033[0m\n", target, prezzo_max);
    } else {
        p = Prenota_Volo(array_filtrati, p, trovati);
        Scrivi_Voli_File_Testo(testa);
    }

    return p;
}


/**
 * @brief Genera in modo casuale un array di posti disponibili unici.
 * @param[in] posti_Per_Volo Numero di posti da generare (1–54).
 * @return Puntatore all'array allocato contenente i numeri dei posti.
 * @note Evita duplicati e rispetta il limite massimo di 54 posti.
 */
unsigned int* genera_Posti_Liberi(unsigned int posti_Per_Volo) {
    if (posti_Per_Volo == 0 || posti_Per_Volo > 54) {
        printf("Numero di posti non valido.\n");
        return NULL;
    }

    unsigned int* array_Posti_Liberi = malloc(posti_Per_Volo * sizeof(unsigned int));
    if (array_Posti_Liberi == NULL) {
        perror("Errore allocazione memoria");
        return NULL;
    }

    int i = 0;
    while (i < posti_Per_Volo) {
        unsigned int posto = (rand() % 54) + 1;

        if (!gia_Presente(array_Posti_Liberi, i, posto)) {
            array_Posti_Liberi[i++] = posto;
        }
    }

    return array_Posti_Liberi;
}

/**
 * @brief Consente all'utente di scegliere manualmente un posto disponibile.
 * @param[in] array Array contenente i posti disponibili.
 * @param[in] posti_Per_Volo Numero di posti disponibili.
 * @return Il numero di posto selezionato manualmente.
 */
unsigned int assegna_Posto_Manuale(unsigned int array[], unsigned int posti_Per_Volo) {
    int valido = 0;
    unsigned int scelta = 0;

    while (valido != 1) {
        stampa_Posti_Disponibili(array , posti_Per_Volo) ;
        printf("Scegli posto:\n");

        scelta = is_unsigned_int();

        for (int i = 0; i < posti_Per_Volo; i++) {
            if (scelta == array[i]) {
                valido = 1;
                break;
            }
        }

        if (valido == 0)
            printf("\033[31mPosto non disponibile. Riprova.\033[0m\n\n");
    }

    printf("Posto %u assegnato.\n", scelta);
    return scelta;
}

/**
 * @brief Assegna automaticamente un posto disponibile scelto casualmente.
 * @param[in] array Array contenente i posti disponibili.
 * @param[in] posti_Per_Volo Numero dei posti totali disponibili.
 * @return Numero del posto assegnato automaticamente.
 * @note Ricorre finché non seleziona un posto valido.
 */
unsigned int assegna_Posto_Automatico(unsigned int array[], unsigned int posti_Per_Volo) {
    unsigned int scelta = (rand() % 54) + 1;
    for (int i = 0; i < posti_Per_Volo; i++) {
        if (scelta == array[i])
            return scelta;
    }
    return assegna_Posto_Automatico(array , posti_Per_Volo);
}

/**
 * @brief Rimuove un posto selezionato dall'array, aggiornando il conteggio totale.
 * @param[in,out] array Array contenente i posti disponibili.
 * @param[in,out] n_posti Puntatore al numero dei posti disponibili (verrà decrementato).
 * @param[in] scelta Numero del posto da rimuovere.
 */
void rimuovi_Posto(unsigned int array[], unsigned int* n_posti, unsigned int scelta) {
    if (array == NULL || *n_posti == 0) {
        puts("\033[31mImpossibile rimuovere il posto. Array vuoto.\033[0m");
        return;
    }

    int index = -1;
    for (unsigned int i = 0; i < *n_posti; i++) {
        if (array[i] == scelta) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("\033[31mPosto %u non trovato.\033[0m\n", scelta);
        return;
    }

    for (unsigned int i = index; i < *n_posti - 1; i++) {
        array[i] = array[i + 1];
    }

    (*n_posti)--;

    printf("\033[36mPosto %u rimosso con successo.\033[0m\n", scelta);
}

/**
 * @brief Gestisce la prenotazione di passeggeri su uno dei voli filtrati.
 * @param[in] v Array di voli filtrati disponibili.
 * @param[in] testa_persone Lista attuale dei passeggeri.
 * @param[in] trovati Numero di voli disponibili nel filtro.
 * @return Lista aggiornata dei passeggeri.
 */
passptr Prenota_Volo(voloptr v[], passptr testa_persone, unsigned int trovati) {
    printf("\n\033[36mVuoi prenotare un volo?\033[0m ");
    voloptr volo_scelto = NULL;
    char* risp = malloc(10);
    if (!risp) return testa_persone;

    do {
        printf("(SI/NO): ");
        risp = is_str(risp);
        converte_Stampatello(risp);

        if (strcmp(risp, "SI") == 0) {
            free(risp);
            volo_scelto = scegli_Volo(v, trovati);

            char* risposta = malloc(10);
            if (!risposta) return testa_persone;

            int num_passeggeri = 0;
            do {
                printf("\nQuanti passeggeri vuoi prenotare? ");
                num_passeggeri = is_int();

                if (num_passeggeri <= 0) {
                    puts("\033[31mDevi inserire almeno un passeggero.\033[0m");
                    continue;
                }

                if (num_passeggeri > (int)estrai_posti(volo_scelto)) {
                    do {
                        printf("I posti rimasti sono %u. Vuoi prenotare comunque? (SI/NO): ",
                               estrai_posti(volo_scelto));
                        risposta = is_str(risposta);
                        converte_Stampatello(risposta);

                        if (strcmp(risposta, "SI") == 0) {
                            num_passeggeri = estrai_posti(volo_scelto);
                            break;
                        } else if (strcmp(risposta, "NO") == 0) {
                            printf("\n\033[33mPrenotazione annullata.\033[0m\n");
                            free(risposta);
                            return testa_persone;
                        } else {
                            puts("\033[31mInput non valido. Inserisci SI o NO.\033[0m");
                        }
                    } while (1);
                }

            } while (num_passeggeri <= 0);

            free(risposta);

            for (unsigned int i = 0; i < num_passeggeri; i++) {
                printf("\n--- Inserimento passeggero %u ---\n", i + 1);
                Crea_Nodo_Persona(&testa_persone, volo_scelto);
            }

            Scrivi_Persone_File_Testo(testa_persone, volo_scelto);
            return testa_persone;
        }

        else if (strcmp(risp, "NO") == 0) {
            free(risp);
            return testa_persone;
        }

        else {
            puts("\033[31mInput non valido. Inserisci SI o NO.\033[0m");
        }

    } while (strcmp(risp, "NO") != 0);

    free(risp);
    return testa_persone;
}


/**
 * @brief Calcola il sovrapprezzo per il bagaglio a mano.
 * @param[in] prezzo Prezzo base del biglietto.
 * @return Incremento sul prezzo del biglietto (10%).
 */
float calcolo_Bagaglio_A_Mano(float prezzo) {
    return 0.10 * prezzo;
}

/**
 * @brief Calcola il sovrapprezzo del bagaglio da stiva in base al peso.
 * @param[in] prezzo Prezzo base del biglietto.
 * @return Sovrapprezzo applicato in base al peso, oppure 0 se rifiutato.
 * @note Peso < 10kg → +12%; Peso ≥ 10kg → +18%; Peso > 23kg → conferma da utente.
 */
float calcolo_Bagaglio_Da_Stiva(float prezzo) {
    char* risp = malloc(10);
    if (!risp) {
        perror("Errore allocazione memoria");
        return 0;
    }

    float peso;

    do {
        printf("\n\033[37mInserisci peso del bagaglio:\033[0m ");
        peso = is_float();

        if (peso <= 0) {
            puts("\033[31mPeso non valido. Riprova.\033[0m");
        }

        else if (peso > 23.00) {
            puts("\033[31mPeso troppo alto. Vuoi reinserire? (SI/NO)\033[0m");

            do {
                risp = is_str(risp);
                converte_Stampatello(risp);

                if (!is_alpha_string(risp)) {
                    invalid_Input();
                    continue;
                }

                if (strcmp(risp, "NO") == 0) {
                    printf("\033[33mNessun incremento di prezzo.\033[0m\n");
                    free(risp);
                    return 0;
                } else if (strcmp(risp, "SI") == 0)
                    break;
                else
                    invalid_Input();

            } while (1);
        }

        else if (peso < 10.00) {
            free(risp);
            return 0.12 * prezzo;
        }

        else {
            free(risp);
            return 0.18 * prezzo;
        }

    } while ((peso <= 0 || peso > 23.00));

    free(risp);
    return 0;
}

/**
 * @brief Reinserisce un posto rimosso nell’array dei posti disponibili, mantenendo ordinamento.
 * @param[in,out] array Array contenente i posti.
 * @param[in,out] n_posti Puntatore al numero attuale di posti (verrà incrementato).
 * @param[in] posto Posto da reinserire.
 */
void reinserisci_posto_ordinato(unsigned int array[], unsigned int* n_posti, unsigned int posto) {
    int i = 0;

    // Trova posizione di inserimento
    while (i < *n_posti && array[i] < posto)
        i++;

    // Shift a destra
    for (int j = *n_posti; j > i; j--) {
        array[j] = array[j - 1];
    }

    array[i] = posto;
    (*n_posti)++;
}
