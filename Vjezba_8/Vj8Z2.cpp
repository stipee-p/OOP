// Vjezba 8, zadatak 2: napisite klase Enemy, Goblin, Bat, Ghost i Level iznad main.

#include <iostream>
#include <string>
#include <vector>

// ovdje napisite klase
class Enemy{
protected:
    std::string name;
    int health;

public:
    Enemy(const std::string& n, int h) : name(n), health(h) {}
    virtual ~Enemy() { std::cout << name << " nestaje\n"; }

    virtual void take_damage(int d)
    {
        health -= d;
    }

    bool is_dead() const {
        return health <= 0;
    }

    void print() const { std::cout << name << ' ' << health << '\n'; }
};
    class Goblin : public Enemy {
public:
    Goblin() : Enemy("Goblin", 20) {}
    };

    class Bat : public Enemy {
        int hits = 0;

public:
    Bat() : Enemy("Bat", 15) {}

    void take_damage(int d) override {
        ++hits;
        if (hits % 2 == 0)
            std::cout << name << " izbjegne udarac\n";
        else
            Enemy::take_damage(d);
    }
};

    class Ghost : public Enemy {
public:
    Ghost() : Enemy("Ghost", 30) {}

    void take_damage(int d) override {
        Enemy::take_damage(d / 2);
    }
};

class Level {
    std::vector<Enemy*> enemies;

public:
    Level() = default;
    Level(const Level&) = delete;
    Level& operator=(const Level&) = delete;

    ~Level() {
        for (Enemy* e : enemies)
            delete e;
    }

    void add(Enemy* e) {
        enemies.push_back(e);
    }

    std::size_t size() const
    {
        return enemies.size();
    }

    void explode(int d) {
        for (Enemy* e : enemies)
            e->take_damage(d);
    }

    void remove_dead() {
        std::size_t j = 0;
        for (std::size_t i = 0; i < enemies.size(); ++i) {
            if (enemies[i]->is_dead())
                delete enemies[i];
            else
                enemies[j++] = enemies[i];
    }
    enemies.resize(j);
    }

    void print() const {
        for (const Enemy* e : enemies)
            e->print();
    }

};

int main()
{
    Level cave;
    cave.add(new Goblin);            // od sada je cave vlasnik neprijatelja
    cave.add(new Bat);
    cave.add(new Ghost);
    cave.add(new Goblin);
    std::cout << cave.size() << '\n';

    cave.explode(10);                // bomba pogodi sve neprijatelje
    cave.print();
    std::cout << "---\n";
    cave.explode(10);
    cave.print();
    std::cout << "---\n";
    cave.remove_dead();
    std::cout << cave.size() << '\n';
    std::cout << "--- kraj ---\n";
    return 0;                        // destruktor klase Level brise preostale neprijatelje
}

/*
Ocekivani ispis:

    4
    Goblin 10
    Bat 5
    Ghost 25
    Goblin 10
    ---
    Bat izbjegne udarac
    Goblin 0
    Bat 5
    Ghost 20
    Goblin 0
    ---
    Goblin nestaje
    Goblin nestaje
    2
    --- kraj ---
    Bat nestaje
    Ghost nestaje
*/
