#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include "utils.h"
#include "webstore.h"
#include "webstore_ui.h"

int main(int argc, char* argv[]) {
    (void) argc;
    (void) argv;
    db_t *database = ioopm_database_create();
    bool run = true;
    while (run)
    {
        char ans = toupper(ask_question_char(
            "[A] Add merchendise\n"
            "[L] List merchendise\n"
            "[D] Remove merchendise \n"
            "[E] Edit merchendise \n"
            "[S] Show stock \n"
            "[P] Replenish \n"
            "[C] Create Cart \n"
            "[R] Remove Cart \n"
            "[+] Add To Cart \n"
            "[-] Remove From Cart \n"
            "[=] Calculate Cost \n"
            "[O] Checkout \n"
            "[Q] Quit\n"));
        switch (ans)
        {
        case 'A':
            ioopm_ui_add_merch(database);
            break;
        case 'L':
            ioopm_ui_list_merchendise(database);
            break;
        case 'D':
            ioopm_ui_remove_merch(database);
            break;
        case 'E':
            ioopm_ui_edit_merch(database);
            break;
        case 'S':
            ioopm_ui_show_stock(database);
            break;
        case 'P':
            ioopm_ui_replenish(database);
            break;
        case 'C':
            ioopm_ui_create_cart(database);
            break;
        case 'R':
            ioopm_ui_remove_cart(database);
            break;
        case '+':
            ioopm_ui_add_to_cart(database);
            break;
        case '-':
            ioopm_ui_remove_from_cart(database);
            break;
        case '=':
            ioopm_ui_calculate_cost(database);
            break;
        case 'O':
            ioopm_ui_checkout(database);
            break;
        case 'Q':
            ioopm_ui_quit(database);
            run = false;
            break;
        }
    }
}