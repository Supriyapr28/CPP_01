#include "Zombie.hpp"

#include <iostream>
#include <string>

int main()
{
	int N;
	std::string name;

	std::cout << "Number of zombies: ";
	std::cin >> N;
	std::cout << "Zombie name: ";
	std::cin >> name;

	Zombie* horde = zombieHorde(N, name);

	for (int i = 0; i < N; i++)
		horde[i].announce();

	delete[] horde;
	return 0;
}
