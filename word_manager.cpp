#include "word_manager.h"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;


// Odebírá mezery z daného stringu.
string remove_spaces(string str)
{
    string temp;
    for (size_t i = 0; i < str.length(); i++)
    {
        if(!isspace(str[i]))
        {
            temp += str[i];
        }
    }
    return temp;
}


// Podle délky word_characters nastavuje všechny znaky masked_word_characters na "_".
void word_manager::set_masked_word_characters()
{
    masked_word_characters.clear();
    for(size_t i = 0; i < word_characters.size(); i++)
    {
        masked_word_characters.push_back("_");
    }
}


// Nastavuje word_characters na danou hodnotu
void word_manager::set_word_characters(vector<string> word_chars)
{
   word_characters = word_chars;
}


// Vrací proměnnou masked_word_characters.
vector<string> word_manager::get_masked_word_characters()
{
    return masked_word_characters;
}


// Vrací proměnnou word_characters.
vector<string> word_manager::get_word_characters()
{
    return word_characters;
}


// Podle prvního znaku určí do kolika bytů je uložen utf8 znak.
int get_utf8_char_size(char character)
{
    if ((character & 0b10000000) == 0b00000000) return 1;
    if ((character & 0b11100000) == 0b11000000) return 2;
    if ((character & 0b11110000) == 0b11100000) return 3;
    if ((character & 0b11111000) == 0b11110000) return 4;
}


// Prochází po znacích zadaný řetězec. Podle prvního bytu získá délku utf8 znaku, následně přidá
// jeden nebo více znaků ze zadaného stringu do vektoru stringů.
vector<string> word_manager::split_to_chars(string str)
{
    vector<string> utf8_characters;
    int index = 0;
    while(index < str.size())
    {
        int char_size = get_utf8_char_size(str[index]);
        utf8_characters.push_back(str.substr(index, char_size));
        index += char_size;
    }
    return utf8_characters;
}


// Podle zadaného čísal nastavuje herní obtížnost.
void word_manager::set_difficulty(int num)
{
    switch (num)
    {
    case 1:
        difficulty = EASY;
        break;
    case 2:
        difficulty = NORMAL;
        break;
    case 3:
        difficulty = HARD;
        break;
    }
}


// Funkce podle obtížnosti vrací název souboru, ze kterého má být vybráno slovo.
string word_manager::get_word_file()
{
    string source;
    switch (difficulty) {
    case EASY:
        source = "easy_words.txt";
        break;
    case NORMAL:
        source = "normal_words.txt";
        break;
    case HARD:
        source = "hard_words.txt";
        break;
    }
    return source;
}


// Funkce načte po řádcích všechna slova ze souboru a poté z nich vybere náhodné.
string get_random_word_from_file(string file_name)
{
    vector<string> words;
    string line;

    ifstream file(file_name);

    while(getline(file, line))
    {
        words.push_back(line);
    }

    file.close();

    srand(time(0));

    int random_word_index = rand() % words.size();
    return words[random_word_index];
}


// Funkce získá název souboru a vybere náhodné slovo. Následně ze slova odstraní mezery rozdělí ho na jednotlivé utf8 znaky a převede případná velká písmena s diakritikou na malá.
// Nastaví proměnnou word_characters, která obsahuje znaky slova které se má uhádnout. Nakonec nastavuje proměnnou masked_word_characters.
void word_manager::set_random_word()
{
    string source_file = get_word_file();

    string random_word = get_random_word_from_file(source_file);
    random_word = remove_spaces(random_word);
    word_characters = split_to_chars(random_word);
    word_characters = czech_specific_symbols_to_lower(word_characters);
    set_masked_word_characters();
}


// Tato funkce vrací true pokud hráč zadá písmeno bez diakritiky a slovo které má uhodnout obsahuje variantu s diakritikou.
// Například pokud zadá "z" a slovo obsahuje "ž" tak se to vyhodnotí jako shoda.
bool czech_specific_symbols_match(string guessed_letter, string masked_letter)
{
    if(masked_letter == "á" && guessed_letter == "a")
    {
        return true;
    }
    if((masked_letter == "é" || masked_letter == "ě") && guessed_letter == "e")
    {
        return true;
    }
    if(masked_letter == "í" && guessed_letter == "i")
    {
        return true;
    }
    if(masked_letter == "ó" && guessed_letter == "o")
    {
        return true;
    }
    if((masked_letter == "ů" || masked_letter == "ú") && guessed_letter == "u")
    {
        return true;
    }
    if(masked_letter == "ý" && guessed_letter == "y")
    {
        return true;
    }
    if(masked_letter == "č" && guessed_letter == "c")
    {
        return true;
    }
    if(masked_letter == "ď" && guessed_letter == "d")
    {
        return true;
    }
    if(masked_letter == "ň" && guessed_letter == "n")
    {
        return true;
    }
    if(masked_letter == "ř" && guessed_letter == "r")
    {
        return true;
    }
    if(masked_letter == "š" && guessed_letter == "s")
    {
        return true;
    }
    if(masked_letter == "ť" && guessed_letter == "t")
    {
        return true;
    }
    if(masked_letter == "ž" && guessed_letter == "z")
    {
        return true;
    }
    return false;
}


// Funkce prochází po znacích hádané slovo a kontroluje zda se písmena neshodují, nebo jestli se nejedná o variantu písmene s diakritikou.
// Při shodě se v maskovaném slově nahradí znak "_" uhodnutým písmenem. Pokud slovo neobsahuje zadané písmeno zvýšší se počítadlo chyb.
// Nakonec je písmeno je přidáno do seznamu již zadaných písmen.
void word_manager::guess_letter(string letter)
{
    bool word_contains_letter = false;
    for(size_t i = 0; i < word_characters.size(); i++)
    {
        if(word_characters[i] == letter || czech_specific_symbols_match(letter, word_characters[i]))
        {
            masked_word_characters[i] = word_characters[i];
            word_contains_letter = true;
        }
    }

    if(!word_contains_letter)
    {
        mistake_counter++;
    }
    used_letters.push_back(letter);
}


// Vrací hodnotu počítadla chyb.
int word_manager::get_mistake_counter()
{
    return mistake_counter;
}


// Vrací seznam použitých písmen.
vector<string> word_manager::get_used_letters()
{
    return  used_letters;
}


// Resetuje počítadlo chyb a seznam použitých písmen.
void word_manager::reset_variables()
{
    mistake_counter = 0;
    used_letters.clear();
}


// Kontroluje zda hráč vyhrál podle toho, že maskované slovo již neobahuje žádné znaky "_" a tudíž jsou všechna písmena uhodnuta.
bool word_manager::did_player_won()
{
    for(size_t i = 0; i < masked_word_characters.size(); i++)
    {
        if(masked_word_characters[i] == "_")
        {
            return false;
        }
    }
    return  true;
}


// Převádí velké znaky s českou diakritikou na malé například "Á" -> "a".
vector<string> word_manager::czech_specific_symbols_to_lower(vector<string> chars)
{
    for(size_t i = 0; i < chars.size(); i++)
    {
        if(chars[i] == "Á")
        {
            chars[i] = "á";
        }
        else if(chars[i] == "É")
        {
            chars[i] = "é";
        }
        else if(chars[i] == "Ě")
        {
            chars[i] = "ě";
        }
        else if(chars[i] == "Í")
        {
            chars[i] = "í";
        }
        else if(chars[i] == "Ó")
        {
            chars[i] = "ó";
        }
        else if(chars[i] == "Ů")
        {
            chars[i] = "ů";
        }
        else if(chars[i] == "Ú")
        {
            chars[i] = "ú";
        }
        else if(chars[i] == "Ý")
        {
            chars[i] = "ý";
        }
        else if(chars[i] == "Č")
        {
            chars[i] = "č";
        }
        else if(chars[i] == "Ď")
        {
            chars[i] = "ď";
        }
        else if(chars[i] == "Ň")
        {
            chars[i] = "ň";
        }
        else if(chars[i] == "Ř")
        {
            chars[i] = "ř";
        }
        else if(chars[i] == "Š")
        {
            chars[i] = "š";
        }
        else if(chars[i] == "Ť")
        {
            chars[i] = "ť";
        }
        else if(chars[i] == "Ž")
        {
            chars[i] = "ž";
        }
    }
    return chars;
}
