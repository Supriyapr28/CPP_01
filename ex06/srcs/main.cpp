#include "Harl.hpp"

#include <iostream>
#include <string>

static int getLevel(const std::string& level)
{
	std::string levels[4] = {"DEBUG", "INFO", "WARNING", "ERROR"};

	for (int i = 0; i < 4; i++)
	{
		if (levels[i] == level)
			return i + 1;
	}
	return 0;
}

int main(int argc, char** argv)
{
	if (argc != 2)
	{
		std::cerr << "Usage: " << argv[0] << " <LEVEL>" << std::endl;
		return 1;
	}

	Harl harl;

	switch (getLevel(argv[1]))
	{
		case 1:
			harl.complain("DEBUG");
			// fall through
		case 2:
			harl.complain("INFO");
			// fall through
		case 3:
			harl.complain("WARNING");
			// fall through
		case 4:
			harl.complain("ERROR");
			break;
		default:
			std::cout << "[ Probably complaining about insignificant problems ]" << std::endl;
	}

	return 0;
}
