
#include <iostream>
#include <string>
#include <unordered_map>

std::unordered_map<char, int> countCharacters(const std::string& text)
{
    std::unordered_map<char, int> characters;

    for (char c : text)
    {
        characters[c]++;
    }

    return characters;
}

bool checkIfAnagram(const std::string& text1, const std::string& text2)
{
    // Różna długość oznacza, że nie są anagramami.
    if (text1.size() != text2.size())
    {
        return false;
    }

    // Zliczamy znaki pierwszego tekstu.
    auto characters = countCharacters(text1);

    // Sprawdzamy znaki drugiego tekstu.
    for (char c : text2)
    {
        auto it = characters.find(c);

        // Znaku nie ma lub wykorzystaliśmy już wszystkie jego wystąpienia.
        if (it == characters.end() || it->second == 0)
        {
            return false;
        }

        // Wykorzystujemy jedno wystąpienie znaku.
        it->second--;
    }

    return true;
}

int main()
{
    std::string text1 = "car";
    std::string text2 = "rbc";

    std::cout << std::boolalpha;
    std::cout << checkIfAnagram(text1, text2) << '\n';

    return 0;
}
