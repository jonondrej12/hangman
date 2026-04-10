#ifndef WORD_MANAGER_H
#define WORD_MANAGER_H
#include <string>
#include <vector>

using namespace std;

class word_manager
{
public:
    // Funkce nastavuje proměnnou, kde jsou zakrytá neuhodnutá písmena.
    void set_masked_word_characters();

    // Funkce nastavuje proměnnou obsahující slovo, které má hráč uhodnout.
    void set_word_characters(vector<string> word_chars);

    // Funkce vrací proměnnou, kde jsou zakrytá neuhodnutá písmena.
    vector<string> get_masked_word_characters();

    // Funkce vrací proměnnou obsahující slovo, které má hráč uhodnout.
    vector<string> get_word_characters();

    // Funkce rozděluje string na vektor stringů, kde každý string obsahuje jeden zank.
    vector<string> split_to_chars(string str);

    // Funkce nastavuje herní obtížnost.
    void set_difficulty(int num);

    // Funkce vrací název souboru, kde jsou uloženy slova pro hru jednoho hráče.
    string get_word_file();

    // Funkce nastavuje slovo, které má být uhodnuto na náhodné slovo ze souboru.
    void set_random_word();

    // Funkce kontroluje, zda hádané slovo obsahuje a podle toho reaguje.
    void guess_letter(string letter);

    // Funkce vrací počítadlo chyb.
    int get_mistake_counter();

    // Funkce vrací vektor již zadaných písmen.
    vector<string> get_used_letters();

    // Funkce resetuje některé proměnné, aby se hra dala hrát znovu.
    void reset_variables();

    // Funkce kontroluje zda hráč vyhrál.
    bool did_player_won();

    // Funkce převede české znaky s diakritikou na malé. Například Č -> č.
    vector<string> czech_specific_symbols_to_lower(vector<string> chars);


private:
    // Vektory stringů, kde jeden string reprezentuje jeden znak.
    // word_characters - znaky hádaného slova
    // masekd_words_characters - znaky hádaného slova, kde sjou zatím neuhodnutá písmena nahrazena znakem "_"
    vector<string> word_characters, masked_word_characters;
    // Enum určující herní obtížnost
    enum Difficulty {
        EASY,
        NORMAL,
        HARD
    };
    // Nastavení výchozí hodnoty na EASY
    Difficulty difficulty = EASY;
    // Obsahuje písmena, která již byla zadána.
    vector<string> used_letters;
    // Počítadlo zadaných znaků, které slovo neobsahuje.
    int mistake_counter = 0;
};

#endif //WORD_MANAGER_H
