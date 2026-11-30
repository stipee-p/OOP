// Program za testiranje: zadatak 1
// Klase Enemy, Goblin, Bat, Ghost i Level te funkciju spawn napisite iznad funkcije main.
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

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
    std::vector<std::unique_ptr<Enemy>> enemies;

public:
    Level() = default;
    Level(const Level&) = delete;
    Level& operator=(const Level&) = delete;

    ~Level() {
        for (Enemy* e : enemies)
            delete e;
    }

    std::unique_ptr spawn(const std::string& type) {
        if (type == "goblin")
            return std::make_unique();
        if (type == "bat")
            return std::make_unique();
        if (type == "ghost")
            return std::make_unique();
    throw std::invalid_argument("nepoznat neprijatelj: " + type);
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
        {
            e->take_damage(d);
        }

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

int main() {
    Level level;
    level.add(spawn("goblin"));
    level.add(spawn("bat"));

    auto ghost = spawn("ghost");
    level.add(std::move(ghost));
    level.print();

    std::cout << "--- bomba 12\n";
    level.explode(12);
    level.print();

    std::cout << "--- bomba 12\n";
    level.explode(12);
    level.print();

    try {
        level.add(spawn("dragon"));
    }
    catch (const std::invalid_argument& e) {
        std::cout << e.what() << '\n';
    }

    // Level copy = level;     // ne smije se prevesti

    std::cout << "--- kraj\n";
}

/* Ocekivani ispis:
Goblin (20)
Bat (15)
Ghost (30)
--- bomba 12
Goblin (8)
Bat (15)
Ghost (24)
--- bomba 12
Goblin nestaje
Bat (3)
Ghost (18)
nepoznat neprijatelj: dragon
--- kraj
Bat nestaje
Ghost nestaje
*/

