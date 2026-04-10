#include "ui_console.h"

#include <iostream>
#include <vector>


using namespace std;



void insert_empty_rows()
{
    for(size_t i = 0; i < 40; i++)
    {
        cout << endl;
    }
}

// Funkce vypisuje do konzole hlavní menu a oznamuje jak spustit jednotlivé možnosti.
void ui_console::print_main_menu()
{
    insert_empty_rows();
    cout << "                  Vyberte herní režim:              " << endl;
    cout << "----------------------------------------------------" << endl;
    cout << "                                                    " << endl;
    cout << "                  Hra jednoho hráče                 " << endl;
    cout << "                                                    " << endl;
    cout << "                  Hra více hráčů                    " << endl;
    cout << "                                                    " << endl;
    cout << "----------------------------------------------------" << endl;
    cout << " Pro hru jednoho hráče zadejte 1, pro hru dvou hráčů" << endl;
    cout << " zadejte 2. Pokud chcete odejít zadejte 3.          " << endl;
    cout << "                                                    " << endl;
}


// Vstupem pro výběr musí být jen jeden zank a to pouze číslo 1-3.
bool ui_console::is_selection_input_valid(string input)
{
    if(input.size() != 1)
    {
        cout << "Zadejte prosím jen jedno číslo." << endl;
        return false;
    }
    char character = input[0];
    if((int)character < 49 || (int)character > 51){
        cout << "Zadali jste neplatný znak." << endl;
        return false;
    }
    return true;
}


// Funkce vypisuje do konzole menu pro výběr obtížnosti a oznamuje jak vybrat jednotlivé možnosti.
void ui_console::print_difficulty_menu()
{
    insert_empty_rows();
    cout << "                  Vyberte obtížnost:                " << endl;
    cout << "----------------------------------------------------" << endl;
    cout << "                                                    " << endl;
    cout << "                     Lehká                          " << endl;
    cout << "                                                    " << endl;
    cout << "                     Střední                        " << endl;
    cout << "                                                    " << endl;
    cout << "                     Těžká                          " << endl;
    cout << "                                                    " << endl;
    cout << "----------------------------------------------------" << endl;
    cout << " Pro lehkou obtížnost zadejte 1, pro střední 2 a pro" << endl;
    cout << " těžkou zadejte 3.                                  " << endl;
    cout << "                                                    " << endl;
}


// Funkce odstraní mezery a převede velká písmena na malá.
string ui_console::sanitize_input(string input)
{
    string helper_string;
    for (size_t i = 0; i < input.size(); i++)
    {
        if(!isspace(input[i]))
        {
            helper_string += tolower(input[i]);
        }
    }
    return helper_string;
}


// Podle počtu špatně vabraných písmen funkce vykreslí odpovídající obrázek šibenice.
void ui_console::show_drawing_ui(int num_mistakes)
{
    insert_empty_rows();
    switch (num_mistakes)
    {
    case 0:
        cout << "                                                    " << endl;
        cout << "                                                    " << endl;
        cout << "                                                    " << endl;
        cout << "                                                    " << endl;
        cout << "                                                    " << endl;
        cout << "                                                    " << endl;
        cout << "                                                    " << endl;
        cout << "                                                    " << endl;
        cout << "                                                    " << endl;
        break;
    case 1:
        cout << "                                                    " << endl;
        cout << "                                                    " << endl;
        cout << "                                                    " << endl;
        cout << "                                                    " << endl;
        cout << "                                                    " << endl;
        cout << "                                                    " << endl;
        cout << "                                                    " << endl;
        cout << "                   ==========                       " << endl;
        cout << "                                                    " << endl;
        break;
    case 2:
        cout << "                                                    " << endl;
        cout << "                                                    " << endl;
        cout << "                         |                          " << endl;
        cout << "                         |                          " << endl;
        cout << "                         |                          " << endl;
        cout << "                         |                          " << endl;
        cout << "                         |                          " << endl;
        cout << "                   ==========                       " << endl;
        cout << "                                                    " << endl;
        break;
    case 3:
        cout << "                                                    " << endl;
        cout << "                      ---+                          " << endl;
        cout << "                         |                          " << endl;
        cout << "                         |                          " << endl;
        cout << "                         |                          " << endl;
        cout << "                         |                          " << endl;
        cout << "                         |                          " << endl;
        cout << "                   ==========                       " << endl;
        cout << "                                                    " << endl;
        break;
    case 4:
        cout << "                                                    " << endl;
        cout << "                     +---+                          " << endl;
        cout << "                     |   |                          " << endl;
        cout << "                         |                          " << endl;
        cout << "                         |                          " << endl;
        cout << "                         |                          " << endl;
        cout << "                         |                          " << endl;
        cout << "                   ==========                       " << endl;
        cout << "                                                    " << endl;
        break;
    case 5:
        cout << "                                                    " << endl;
        cout << "                     +---+                          " << endl;
        cout << "                     |   |                          " << endl;
        cout << "                     O   |                          " << endl;
        cout << "                         |                          " << endl;
        cout << "                         |                          " << endl;
        cout << "                         |                          " << endl;
        cout << "                   ==========                       " << endl;
        cout << "                                                    " << endl;
        break;
    case 6:
        cout << "                                                    " << endl;
        cout << "                     +---+                          " << endl;
        cout << "                     |   |                          " << endl;
        cout << "                     O   |                          " << endl;
        cout << "                     |   |                          " << endl;
        cout << "                         |                          " << endl;
        cout << "                         |                          " << endl;
        cout << "                   ==========                       " << endl;
        cout << "                                                    " << endl;
        break;
    case 7:
        cout << "                                                    " << endl;
        cout << "                     +---+                          " << endl;
        cout << "                     |   |                          " << endl;
        cout << "                     O   |                          " << endl;
        cout << "                    /|   |                          " << endl;
        cout << "                         |                          " << endl;
        cout << "                         |                          " << endl;
        cout << "                   ==========                       " << endl;
        cout << "                                                    " << endl;
        break;
    case 8:
        cout << "                                                    " << endl;
        cout << "                     +---+                          " << endl;
        cout << "                     |   |                          " << endl;
        cout << "                     O   |                          " << endl;
        cout << "                    /|\\  |                          " << endl;
        cout << "                         |                          " << endl;
        cout << "                         |                          " << endl;
        cout << "                   ==========                       " << endl;
        cout << "                                                    " << endl;
        break;
    case 9:
        cout << "                                                    " << endl;
        cout << "                     +---+                          " << endl;
        cout << "                     |   |                          " << endl;
        cout << "                     O   |                          " << endl;
        cout << "                    /|\\  |                          " << endl;
        cout << "                    /    |                          " << endl;
        cout << "                         |                          " << endl;
        cout << "                   ==========                       " << endl;
        cout << "                                                    " << endl;
        break;
    case 10:
        cout << "                                                    " << endl;
        cout << "                     +---+                          " << endl;
        cout << "                     |   |                          " << endl;
        cout << "                     O   |                          " << endl;
        cout << "                    /|\\  |                          " << endl;
        cout << "                    / \\  |                          " << endl;
        cout << "                         |                          " << endl;
        cout << "                   ==========                       " << endl;
        cout << "                                                    " << endl;
        break;
    }

}


// Vypíše seznam již zadaných písmen oddělených čárkami.
void ui_console::show_used_letters_ui(vector<string> used_letters)
{
    cout << " Již použitá písmena:                               " << endl;
    for(size_t i = 0; i < used_letters.size(); i++)
    {
        cout << " " << used_letters[i] << ",";
        if(i == 16)
        {
            cout << endl;
        }
    }
    cout << "                                                    " << endl;
}


// Funkce vypisuje hádané slovo, kde sjou zatím neuhodnutá písmena nahrazena čárkami.
void ui_console::show_guessed_word_ui(vector<string> masked_word)
{
    cout << "                                                    " << endl;
    cout << " Hledané slovo:                                     " << endl;
    for(size_t i = 0; i < masked_word.size(); i++)
    {
        cout << masked_word[i];
    }
    cout << endl;
}


// Funkce kontroluje správnost zadaného písmene, když hráč hádá. Hráč může zadat pouze jedno písmeno a to a-z, které již nebylo zadáno předtím.
bool ui_console::is_letter_input_valid(string input, vector<string> used_letters)
{
    if(input.size() != 1)
    {
        cout << "Zadejte prosím jen jedno písmeno." << endl;
        return false;
    }
    char character = input[0];
    if((int)character < 97 || (int)character > 122){
        cout << "Zadali jste neplatný znak." << endl;
        return false;
    }
    for(size_t i = 0; i < used_letters.size(); i++)
    {
        if(used_letters[i] == input)
        {
            cout << "Toto písmeno již bylo zadáno." << endl;
            return false;
        }
    }
    return true;
}


// Funkce oznamuje hráči že prohrál a vypisuje slovo, které měl uhodnout.
void ui_console::show_losing_ui(vector<string> word)
{
    cout << "                                                    " << endl;
    cout << " Prohráli jste!                                     " << endl;
    cout << " Slovo bylo:                                        " << endl;
    for(size_t i = 0; i < word.size(); i++)
    {
        cout << word[i];
    }
    cout << endl;
}


// Funkce oznamuje hráči že vyhrál.
void ui_console::show_winning_ui()
{
    cout << "                                                    " << endl;
    cout << " Vyhráli jste!                                      " << endl;
}


// Funkce oznamuje konec hry.
void ui_console::show_end_ui()
{
    string helper_string;
    cout << "----------------------------------------------------" << endl;
    cout << " Zmáčkněte enter pro návrat do menu.                " << endl;
    getline(cin, helper_string);
}


// Ve hře více hráčů tatot funkce oznamuje hráči aby zadal slovo, které se bude druhý hráč snažit uhodnout.
void ui_console::show_player_word_input_ui()
{
    insert_empty_rows();
    cout << "    Zadejte slovo, které má druhý hráč uhodnout.    " << endl;
    cout << "----------------------------------------------------" << endl;
}


// Funkce kontroluje zda se jedná o písmeno a-z.
bool is_it_normal_letter(string str)
{
    if(str.size() == 1)
    {
        if(str[0] >= 97 && str[0] <= 122)
        {
            return true;
        }
    }
    return false;
}


// Funkce kontroluje zda se jedná o znak s českou diakritikou.
bool is_it_czech_specific_letter(string str)
{
    if(str == "á" || str == "é" || str == "í" || str == "ó" || str == "ú" ||
        str == "ů" || str == "ý" || str == "ě" || str == "č" || str == "ď" ||
        str == "ň" || str == "ř" || str == "š" || str == "ť" || str == "ž")
    {
        return true;
    }
    return false;
}


// Funkce kontroluje, že hráč nezadal prázdný vstup. Pokud hráč zadal slovo, které obsahuje jiné znaky než písmena a-z nebo písmena s českou diakritikou
// je na chybu upozorňen a vstup není uznán za validní.
bool ui_console::is_word_input_valid(vector<string> word_chars)
{
    if(word_chars.size() == 0)
    {
        cout << "Nic jste nezadali" << endl;
        return false;
    }
    for(size_t i = 0; i < word_chars.size(); i++)
    {
        if(!is_it_normal_letter(word_chars[i]) && !is_it_czech_specific_letter(word_chars[i]))
        {
            cout << "Zadali jste neplatné znaky. Zadejte prosím znaky a-z případně s diakritikou." << endl;
            return false;
        }
    }
    return true;
}
