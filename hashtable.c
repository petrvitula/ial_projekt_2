/*
 * Tabulka s rozptýlenými položkami
 *
 * S využitím datových typů ze souboru hashtable.h a připravených koster
 * funkcí implementujte tabulku s rozptýlenými položkami s explicitně
 * zretězenými synonymy.
 *
 * Při implementaci uvažujte velikost tabulky HT_SIZE.
 */

#include "hashtable.h"
#include <stdlib.h>
#include <string.h>

int HT_SIZE = MAX_HT_SIZE;

/*
 * Rozptylovací funkce která přidělí zadanému klíči index z intervalu
 * <0,HT_SIZE-1>. Ideální rozptylovací funkce by měla rozprostírat klíče
 * rovnoměrně po všech indexech. Zamyslete sa nad kvalitou zvolené funkce.
 */
int get_hash(char *key) {
  int result = 1;
  int length = strlen(key);
  for (int i = 0; i < length; i++) {
    result += key[i];
  }
  return (result % HT_SIZE);
}

/*
 * Inicializace tabulky — zavolá sa před prvním použitím tabulky.
 */
void ht_init(ht_table_t *table) {
    // set value to null for each index in the table
    for (int i = 0; i < HT_SIZE; i++) {
        (*table)[i] = NULL;
    }
}

/*
 * Vyhledání prvku v tabulce.
 *
 * V případě úspěchu vrací ukazatel na nalezený prvek; v opačném případě vrací
 * hodnotu NULL.
 */
ht_item_t *ht_search(ht_table_t *table, char *key) {
    // get index using hash function
    int index = get_hash(key);
    
    // pointer to first item in list at given index
    ht_item_t *current = (*table)[index];
    
    // traverse list at this index
    while (current != NULL) {
        // compare keys - if key matches, return the item
        if (strcmp(current->key, key) == 0) {
            return current;
        }
        // move to next item in list
        current = current->next;
    }
    
    // if key was not found, return null
    return NULL;
}


/*
 * Vložení nového prvku do tabulky.
 *
 * Pokud prvek s daným klíčem už v tabulce existuje, nahraďte jeho hodnotu.
 *
 * Při implementaci využijte funkci ht_search. Pri vkládání prvku do seznamu
 * synonym zvolte nejefektivnější možnost a vložte prvek na začátek seznamu.
 */
void ht_insert(ht_table_t *table, char *key, float value) {
    int index = get_hash(key); // get index using hash function
    ht_item_t *item = ht_search(table, key); // search for existing item

    if (item != NULL) {
        // if item with given key exists, update its value
        item->value = value;
        return;
    }

    // if item doesn't exist, allocate memory for new item
    ht_item_t *new_item = malloc(sizeof(ht_item_t));
    if (new_item == NULL) {
        // check if allocation was successful
        return;
    }

    // allocate memory for key and copy its value
    new_item->key = malloc(strlen(key) + 1);
    if (new_item->key == NULL) {
        // check if allocation was successful
        free(new_item); // free already allocated item
        return;
    }
    strcpy(new_item->key, key); // copy the key

    new_item->value = value; // set the value
    new_item->next = (*table)[index]; // insert item at start of synonym list
    (*table)[index] = new_item; // update the table
}

/*
 * Získání hodnoty z tabulky.
 *
 * V případě úspěchu vrací funkce ukazatel na hodnotu prvku, v opačném
 * případě hodnotu NULL.
 *
 * Při implementaci využijte funkci ht_search.
 */
float *ht_get(ht_table_t *table, char *key) {
    // use ht_search to find item with given key
    ht_item_t *item = ht_search(table, key);

    // if item exists, return pointer to its value
    if (item != NULL) {
        return &(item->value);
    }

    // if item with given key is not found, return null
    return NULL;
}

/*
 * Smazání prvku z tabulky.
 *
 * Funkce korektně uvolní všechny alokované zdroje přiřazené k danému prvku.
 * Pokud prvek neexistuje, funkce nedělá nic.
 *
 * Při implementaci NEPOUŽÍVEJTE funkci ht_search.
 */
void ht_delete(ht_table_t *table, char *key) {
    int index = get_hash(key);  // get index using hash function
    ht_item_t *current = (*table)[index];
    ht_item_t *previous = NULL;

    // iterate through synonym list at given index
    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {  // if we find item with matching key
            if (previous == NULL) {
                // if it's first item in list, update table pointer
                (*table)[index] = current->next;
            } else {
                // otherwise redirect previous item's pointer to next item
                previous->next = current->next;
            }
            free(current);  // free memory for found item
            return;         // end function
        }
        // move to next item in list
        previous = current;
        current = current->next;
    }
}

/*
 * Smazání všech prvků z tabulky.
 *
 * Funkce korektně uvolní všechny alokované zdroje a uvede tabulku do stavu po 
 * inicializaci.
 */
void ht_delete_all(ht_table_t *table) {
    for (int i = 0; i < HT_SIZE; i++) {  // for each index in table
        ht_item_t *current = (*table)[i];
        
        while (current != NULL) {  // while there are items in the list
            ht_item_t *to_delete = current;  // store pointer to current item
            current = current->next;          // move to next item
            free(to_delete->key);             // free the key
            free(to_delete);                  // free the item
        }
        
        // set pointer to null for this index
        (*table)[i] = NULL;
    }
}

