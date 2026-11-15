// Vjezba 6, zadatak 3: napisite klasu LogFile i funkciju log_songs iznad main.

#define _CRT_SECURE_NO_WARNINGS    // za Visual Studio: dopusta std::fopen
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

// ovdje napisite klasu LogFile i funkciju log_songs

class LogFile
{
    std::FILE *f;

    public:
        LogFile(const std::string& name) : f(std::fopen(name.c_str(), "a")){}

        ~LogFile()
        {
            if(f)
                std::fclose(f);
        }

        LogFile(const LogFile&) = delete;

        void write(const std::string& line)
        {
            if(f)
                std::fputs((line + "\n").c_str(), f);
        }
};

int log_songs(const std::vector<std::string>& titles)
{
    LogFile log("played.log");
    int br = 0;
    for(const std::string& t : titles)
    {
        if(t == "STOP")
            return br;
        log.write(t);
        br++;
    }
    return br;
}

int main()
{
    std::remove("played.log");     // brise datoteku iz prethodnog pokretanja
    int n = log_songs({"Superhero", "Sports", "STOP", "Matador"});
    std::cout << n << '\n';
    std::cout << log_songs({"One Rizla"}) << '\n';

    // ispis sadrzaja datoteke
    std::FILE* f = std::fopen("played.log", "r");
    char line[100];
    while (std::fgets(line, sizeof line, f))
        std::cout << line;
    std::fclose(f);
    return 0;
}

/*
Ocekivani ispis:

    2
    1
    Superhero
    Sports
    One Rizla
*/
