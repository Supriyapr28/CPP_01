#include "Zombie.hpp"

int main()
{
    Zombie* ptr = newZombie("Bob");
    ptr->announce();
    delete ptr;

    randomChump("Alice");

    return 0;
}
