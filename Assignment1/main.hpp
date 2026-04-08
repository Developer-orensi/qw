#include <string>
#include <vector>

class ManaCore {
private:
    int amount;
public:
    ManaCore(int _amount) : amount(_amount) {};
    int GetAmount() const { return amount; }
};

class Weapon {
private:
    std::string name;
    int damage;
public:
    Weapon(std::string _name, int _damage) : name(_name), damage(_damage) {};
    
    std::string GetName() const { return name; }
    int GetDamage() const { return damage; }
};

class Monster {
protected:
    std::string name;
    Weapon* equippedWeapon;
public:
    Monster(std::string _name, Weapon* weapon) : name(_name), equippedWeapon(weapon) {}
    void Attack() const;
};

class Goblin : public Monster {
public:
    Goblin(Weapon* weapon);
    void Attack() const;
};

class Dragon : public Monster {
private:
    ManaCore* manaCore;
public:
    Dragon(int mana);
    void Attack() const;
};

class Dungeon {
private:
    std::vector<Monster*> monsters;
public:
    void SpawnMonster(Monster* monster) {
        this->monsters.push_back(monster);
    }
    
    void TriggerAllAttacks() const;
};