/*
 * Použití binárních vyhledávacích stromů.
 *
 * S využitím Vámi implementovaného binárního vyhledávacího stromu (soubory ../iter/btree.c a ../rec/btree.c)
 * implementujte triviální funkci letter_count. Všimněte si, že výstupní strom může být značně degradovaný 
 * (až na úroveň lineárního seznamu). Jako typ hodnoty v uzlu stromu využijte 'INTEGER'.
 * 
 */

#include "../btree.h"
#include <stdio.h>
#include <stdlib.h>


/**
 * Vypočítání frekvence výskytů znaků ve vstupním řetězci.
 * 
 * Funkce inicilializuje strom a následně zjistí počet výskytů znaků a-z (case insensitive), znaku 
 * mezery ' ', a ostatních znaků (ve stromu reprezentováno znakem podtržítka '_'). Výstup je v 
 * uložen ve stromu.
 * 
 * Například pro vstupní řetězec: "abBccc_ 123 *" bude strom po běhu funkce obsahovat:
 * 
 * key | value
 * 'a'     1
 * 'b'     2
 * 'c'     3
 * ' '     2
 * '_'     5
 * 
 * Pro implementaci si můžete v tomto souboru nadefinovat vlastní pomocné funkce.
*/


/*
 * This function counts frequency of characters in the input string:
 * - Converts uppercase letters to lowercase (a-z)
 * - Counts spaces ' ' separately
 * - Groups all other characters under '_'
 * Uses binary search tree where:
 * - Key is the character
 * - Value is the count of occurrences
 * For each character, either increments existing count or adds new node with count=1
 * 
 * Note: This comment block is for personal understanding of the implementation
 */
void letter_count(bst_node_t **tree, char *input) {
    // check for null or empty input
    if (input == NULL || input[0] == '\0') {
        return;
    }

    // init empty tree
    bst_init(tree);
    
    // go through each char
    for(int i = 0; input[i] != '\0'; i++) {
        char c = input[i];
        
        // make uppercase letters lowercase
        if(c >= 'A' && c <= 'Z') {
            c = c + ('a' - 'A');
        }
        
        // decide what char to count
        char key;
        if((c >= 'a' && c <= 'z') || c == ' ') {
            key = c;
        } else {
            key = '_';  // other chars count as '_'
        }
        
        // look for char in tree
        bst_node_content_t *value;
        if(bst_search(*tree, key, &value)) {
            // found it - add 1 to count
            ((int*)value->value)[0]++;
        } else {
            // not found - add new with count 1
            int *new_value = malloc(sizeof(int));
            *new_value = 1;
            bst_node_content_t new_content = { (void*)new_value };
            bst_insert(tree, key, new_content);
        }
    }
}