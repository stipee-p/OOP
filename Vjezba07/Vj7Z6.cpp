#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>

struct WordCount {
    std::string word;
    int count;
};

std::string clean(const std::string& word)
{
    std::string result;
    for (char c : word) {
        if (std::isalpha(static_cast<unsigned char>(c)))
            result += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return result;
}

int main()
{
    std::ifstream in("tekst.txt");
    if (!in) {
        std::cout << "Datoteka ne postoji\n";
        return 1;
    }

    std::map<std::string, int> freq;
    std::string word;
    while (in >> word) {
        std::string w = clean(word);
        if (w.empty())
            continue;
        ++freq[w];
    }

    std::cout << "razlicitih rijeci: " << freq.size() << '\n';
    std::cout << "alice: " << (freq.count("alice") ? freq["alice"] : 0) << '\n';

    std::vector<WordCount> v;
    for (const auto& p : freq)
        v.push_back({p.first, p.second});

    std::sort(v.begin(), v.end(), [](const WordCount& a, const WordCount& b) {
        if (a.count != b.count)
            return a.count > b.count;
        return a.word < b.word;
    });

    for (std::size_t i = 0; i < v.size() && i < 5; ++i)
        std::cout << v[i].word << ": " << v[i].count << '\n';
    return 0;
}