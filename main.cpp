#include <iostream>
#include "ui_console.h"
#include "word_manager.h"

using namespace std;

word_manager word_man;
ui_console ui;

// Funkce ve smyčce provádí tyto úkony: vykreslení obrázku šibenice podle počtu chyb, vypsání využitých písmen a vypsání zamaskovaného slova.
// Dále funkce zkontroluje, zda hráč vyhrál, pokud ano ukáže příslušné ui a ukončí hru.
// Pokud hráč neudělal 10 a více chyb (neprohrál) je vyzván aby zadal další písmeno. POkud zadal validní písmeno, tak proběhne kontrola, zda se nachází v hádaném slově.
// Pokud hráč prohrál ukáže se příslušné ui a hra skončí.
void play_game()
{
    while(true){
        ui.show_drawing_ui(word_man.get_mistake_counter());
        ui.show_used_letters_ui(word_man.get_used_letters());
        ui.show_guessed_word_ui(word_man.get_masked_word_characters());

        if(word_man.did_player_won())
        {
            ui.show_winning_ui();
            ui.show_end_ui();
            break;
        }
        if(word_man.get_mistake_counter() < 10)
        {
            cout << endl;
            cout << " Zadejte písmeno a-z bez diakritiky: " << endl;
            string input, sanitized_input;
            getline(cin, input);
            sanitized_input = ui.sanitize_input(input);
            while(!ui.is_letter_input_valid(sanitized_input,  word_man.get_used_letters()))
            {
                cout << endl;
                cout << " Zadejte písmeno a-z bez diakritiky: " << endl;
                getline(cin, input);
                sanitized_input = ui.sanitize_input(input);
            }
            word_man.guess_letter(sanitized_input);
        }
        else
        {
            ui.show_losing_ui(word_man.get_word_characters());
            ui.show_end_ui();
            break;
        }
    }
}


// Uživateli se nejprve zobrazí hlavní menu, kde má na výběr mezi hrou jednoho hráče, hrou více hráčů a opuštěním hry.
// Pokud vybere hru jednoho hráče, zobrazí se menu pro výběr obtížnosti.
// Po výběru obtížnosti se vybere náhodné slovo podle obtížnosti a hra je spuštěna.
// Při výběru hry více hráčů se nejrpve zobrazí výzva pro zadání slova, které má druhý hráč uhodnout.
int main()
{
#ifdef _WIN32
    system("chcp 65001");
#endif
    while(true)
    {
        ui.print_main_menu();

        string input;
        getline(cin, input);
        string sanitized_input = ui.sanitize_input(input);

        while(!ui.is_selection_input_valid(sanitized_input))
        {
            getline(cin, input);
            sanitized_input = ui.sanitize_input(input);
        }
        if(sanitized_input == "1")
        {
            ui.print_difficulty_menu();
            getline(cin, input);
            sanitized_input = ui.sanitize_input(input);
            while (!ui.is_selection_input_valid(sanitized_input))
            {
                getline(cin, input);
                sanitized_input = ui.sanitize_input(input);
            }

            word_man.reset_variables();
            if(sanitized_input == "1")
            {
                word_man.set_difficulty(1);
            }
            else if(sanitized_input == "2")
            {
                word_man.set_difficulty(2);
            }
            else if(sanitized_input == "3")
            {
                word_man.set_difficulty(3);
            }
            word_man.set_random_word();
            play_game();
        }
        else if(sanitized_input == "2")
        {
            ui.show_player_word_input_ui();
            getline(cin, input);
            sanitized_input = ui.sanitize_input(input);
            vector<string> input_chars = word_man.split_to_chars(sanitized_input);
            input_chars = word_man.czech_specific_symbols_to_lower(input_chars);
            while (!ui.is_word_input_valid(input_chars))
            {
                getline(cin, input);
                sanitized_input = ui.sanitize_input(input);
                input_chars = word_man.split_to_chars(sanitized_input);
                input_chars = word_man.czech_specific_symbols_to_lower(input_chars);
            }
            word_man.reset_variables();
            word_man.set_word_characters(input_chars);
            word_man.set_masked_word_characters();
            play_game();
        }
        else if(sanitized_input == "3")
        {
            break;
        }
    }
}



