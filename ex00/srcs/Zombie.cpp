#include "Zombie.hpp"
#include <iostream>

Zombie::Zombie(std::string zombie_name){
    this->name = zombie_name;
}

Zombie::~Zombie()
{
    std::cout << name << " is destroyed" << std::endl;
}

void Zombie::announce(void)
{
    std::cout << name << ": BraiiiiiiinnnzzzZ..." << std::endl;
}
