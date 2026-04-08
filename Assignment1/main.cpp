#include "main.hpp"
#include <iostream>

void Goblin::Attack() const {
    std::cout << this->name << " attacks with " << this->equippedWeapon->GetName() << " (" << this->equippedWeapon->GetDamage() << " damage)" << std::endl;
}

void Dragon::Attack() const {
    std::cout << this->name << " attacks with " << this->manaCore->GetAmount() << " mana" << std::endl;
}