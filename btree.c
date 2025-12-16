/*
 * Binární vyhledávací strom — rekurzivní varianta
 *
 * S využitím datových typů ze souboru btree.h a připravených koster funkcí
 * implementujte binární vyhledávací strom pomocí rekurze.
 */

#include "../btree.h"
#include <stdio.h>
#include <stdlib.h>

/*
 * Inicializace stromu.
 *
 * Uživatel musí zajistit, že inicializace se nebude opakovaně volat nad
 * inicializovaným stromem. V opačném případě může dojít k úniku paměti (memory
 * leak). Protože neinicializovaný ukazatel má nedefinovanou hodnotu, není
 * možné toto detekovat ve funkci.
 */
void bst_init(bst_node_t **tree) {
    *tree = NULL;  // sets tree to NULL, which means it's empty
}

/*
 * Vyhledání uzlu v stromu.
 *
 * V případě úspěchu vrátí funkce hodnotu true a do proměnné value zapíše
 * ukazatel na obsah daného uzlu. V opačném případě funkce vrátí hodnotu false a proměnná
 * value zůstává nezměněná.
 *
 * Funkci implementujte rekurzivně bez použité vlastních pomocných funkcí.
 */
bool bst_search(bst_node_t *tree, char key, bst_node_content_t **value) {
    if (tree == NULL) {
        return false;  // base case: key not found
    }
    
    if (tree->key == key) {
        *value = &tree->content;  // key found, set pointer to node content
        return true;
    }
    
    // recursive search in left or right subtree
    if (key < tree->key) {
        return bst_search(tree->left, key, value);  // search left
    } else {
        return bst_search(tree->right, key, value);  // search right
    }
}


/*
 * Vložení uzlu do stromu.
 *
 * Pokud uzel se zadaným klíče už ve stromu existuje, nahraďte jeho hodnotu.
 * Jinak vložte nový listový uzel.
 *
 * Výsledný strom musí splňovat podmínku vyhledávacího stromu — levý podstrom
 * uzlu obsahuje jenom menší klíče, pravý větší.
 *
 * Funkci implementujte rekurzivně bez použití vlastních pomocných funkcí.
 */
void bst_insert(bst_node_t **tree, char key, bst_node_content_t value) {
    // base case: if tree is empty, create new node
    if (*tree == NULL) {
        *tree = (bst_node_t *)malloc(sizeof(bst_node_t));
        if (*tree == NULL) {
            exit(1);
        }
        (*tree)->key = key;
        (*tree)->content = value;
        (*tree)->left = NULL;
        (*tree)->right = NULL;
        return;
    }

    // if node with given key already exists, replace its value
    if ((*tree)->key == key) {
        (*tree)->content = value;
    }
    // recursive insertion into left subtree
    else if (key < (*tree)->key) {
        bst_insert(&(*tree)->left, key, value);
    }
    // recursive insertion into right subtree
    else {
        bst_insert(&(*tree)->right, key, value);
    }
}


/*
 * Pomocná funkce která nahradí uzel nejpravějším potomkem.
 *
 * Klíč a hodnota uzlu target budou nahrazeny klíčem a hodnotou nejpravějšího
 * uzlu podstromu tree. Nejpravější potomek bude odstraněný. Funkce korektně
 * uvolní všechny alokované zdroje odstraněného uzlu.
 *
 * Funkce předpokládá, že hodnota tree není NULL.
 *
 * Tato pomocná funkce bude využitá při implementaci funkce bst_delete.
 *
 * Funkci implementujte rekurzivně bez použití vlastních pomocných funkcí.
 */
void bst_replace_by_rightmost(bst_node_t *target, bst_node_t **tree) {
    // searching for the rightmost node in subtree
    if ((*tree)->right == NULL) {
        // rightmost node found, copying its key and value to target node
        target->key = (*tree)->key;
        target->content = (*tree)->content;

        // store reference to left subtree if it exists
        bst_node_t *left_subtree = (*tree)->left;

        // free the rightmost node
        free(*tree);

        // assign left subtree to original node position (if exists)
        *tree = left_subtree;
    } else {
        // recursively search for rightmost node
        bst_replace_by_rightmost(target, &(*tree)->right);
    }
}


/*
 * Odstranění uzlu ze stromu.
 *
 * Pokud uzel se zadaným klíčem neexistuje, funkce nic nedělá.
 * Pokud má odstraněný uzel jeden podstrom, zdědí ho rodič odstraněného uzlu.
 * Pokud má odstraněný uzel oba podstromy, je nahrazený nejpravějším uzlem
 * levého podstromu. Nejpravější uzel nemusí být listem.
 *
 * Funkce korektně uvolní všechny alokované zdroje odstraněného uzlu.
 *
 * Funkci implementujte rekurzivně pomocí bst_replace_by_rightmost a bez
 * použití vlastních pomocných funkcí.
 */
void bst_delete(bst_node_t **tree, char key) {
    if (*tree == NULL) {
        // node doesn't exist, do nothing
        return;
    }

    if (key < (*tree)->key) {
        // key is smaller, search in left subtree
        bst_delete(&(*tree)->left, key);
    } else if (key > (*tree)->key) {
        // key is larger, search in right subtree
        bst_delete(&(*tree)->right, key);
    } else {
        // node with key found

        // case: node with no children
        if ((*tree)->left == NULL && (*tree)->right == NULL) {
            free(*tree);
            *tree = NULL;
        }
        // case: node with one child (right child exists)
        else if ((*tree)->left == NULL) {
            bst_node_t *temp = *tree;
            *tree = (*tree)->right;
            free(temp);
        }
        // case: node with one child (left child exists)
        else if ((*tree)->right == NULL) {
            bst_node_t *temp = *tree;
            *tree = (*tree)->left;
            free(temp);
        }
        // case: node with two children
        else {
            bst_replace_by_rightmost(*tree, &(*tree)->left);
        }
    }
}


/*
 * Zrušení celého stromu.
 *
 * Po zrušení se celý strom bude nacházet ve stejném stavu jako po
 * inicializaci. Funkce korektně uvolní všechny alokované zdroje rušených
 * uzlů.
 *
 * Funkci implementujte rekurzivně bez použití vlastních pomocných funkcí.
 */
void bst_dispose(bst_node_t **tree) {
    if (*tree == NULL) {
        // if tree is empty, do nothing
        return;
    }

    // recursively free left subtree
    bst_dispose(&(*tree)->left);

    // recursively free right subtree 
    bst_dispose(&(*tree)->right);

    // free current node
    free(*tree);
    *tree = NULL; // set pointer to NULL so tree is in correct state after disposal
}


/*
 * Preorder průchod stromem.
 *
 * Pro aktuálně zpracovávaný uzel zavolejte funkci bst_add_node_to_items.
 *
 * Funkci implementujte rekurzivně bez použití vlastních pomocných funkcí.
 */
void bst_preorder(bst_node_t *tree, bst_items_t *items) {
    if (tree == NULL) {
        // if node is empty, do nothing
        return;
    }

    // process current node
    bst_add_node_to_items(tree, items);

    // recursively process left subtree
    bst_preorder(tree->left, items);

    // recursively process right subtree
    bst_preorder(tree->right, items);
}


/*
 * Inorder průchod stromem.
 *
 * Pro aktuálně zpracovávaný uzel zavolejte funkci bst_add_node_to_items.
 *
 * Funkci implementujte rekurzivně bez použití vlastních pomocných funkcí.
 */
void bst_inorder(bst_node_t *tree, bst_items_t *items) {
    if (tree == NULL) {
        // if node is empty, do nothing
        return;
    }

    // recursively process left subtree
    bst_inorder(tree->left, items);

    // process current node
    bst_add_node_to_items(tree, items);

    // recursively process right subtree
    bst_inorder(tree->right, items);

}


/*
 * Postorder průchod stromem.
 *
 * Pro aktuálně zpracovávaný uzel zavolejte funkci bst_add_node_to_items.
 *
 * Funkci implementujte rekurzivně bez použití vlastních pomocných funkcí.
 */
void bst_postorder(bst_node_t *tree, bst_items_t *items) {
    if (tree == NULL) {
        // if node is empty, do nothing
        return;
    }

    // recursively process left subtree
    bst_postorder(tree->left, items);

    // recursively process right subtree
    bst_postorder(tree->right, items);

    // process current node
    bst_add_node_to_items(tree, items);
}

