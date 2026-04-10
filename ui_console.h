#ifndef UI_CONSOLE_H
#define UI_CONSOLE_H

#include <string>
#include <vector>

using namespace std;

class ui_console {
public:
    // Zobrazí ui pro hlavní menu.
    void print_main_menu();

    // Kontroluje zda hráč zadal validní vstup pro výběr herního řežimu / obtížnosti.
    bool is_selection_input_valid(string input);

    // Zobrazuje ui pro výběr herní obtížnosti.
    void print_difficulty_menu();

    // Funkce odebírá mezery a převádí velká písmena na malá.
    string sanitize_input(string input);

    // Podle počítadla chyb zobrazí příslušný obrázek šibenice.
    void show_drawing_ui(int num_mistakes);

    // Zobrazuje výpis již zadaných písmen.
    void show_used_letters_ui(vector<string> used_letters);

    // Zobrazuje maskované slovo kde jsou ukázaná uhádnutá písmena a jejich pozice. Zatím neuhodnutá písmena jsou nahrazena znakem "_".
    void show_guessed_word_ui(vector<string> masked_word);

    // Kontoluje vstup který hráč zadává, když hádá písmeno, které by mohlo hádané slovo obsahovat.
    bool is_letter_input_valid(string input, vector<string> used_letters);

    // Zobrazuje ui pro hráčovu prohru.
    void show_losing_ui(vector<string> word);

    // Zobrazuje ui pro hráčovu výhru.
    void show_winning_ui();

    // Funkce oznamuje že hra skončila.
    void show_end_ui();

    // Funkce zobrauje nápis oznamující, aby hráč zadal slovo, které má druhý hráč uhodnout.
    void show_player_word_input_ui();

    // Funkce kontroluje validitu slova, které jedne hráč zadá a druhý má uhodnout.
    bool is_word_input_valid(vector<string> word_chars);
};



#endif //UI_CONSOLE_H
