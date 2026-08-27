#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

static std::string replaceAll(std::string content, const std::string& s1, const std::string& s2)
{
	std::size_t pos = 0;

	while ((pos = content.find(s1, pos)) != std::string::npos)
	{
		content.erase(pos, s1.length());
		content.insert(pos, s2);
		pos += s2.length();
	}
	return content;
}

int main(int argc, char** argv)
{
	if (argc != 4)
	{
		std::cerr << "Usage: " << argv[0] << " <filename> <s1> <s2>" << std::endl;
		return 1;
	}

	const std::string filename = argv[1];
	const std::string s1 = argv[2];
	const std::string s2 = argv[3];

	if (s1.empty())
	{
		std::cerr << "Error: s1 must not be empty." << std::endl;
		return 1;
	}

	std::ifstream input(filename.c_str());
	if (!input.is_open())
	{
		std::cerr << "Error: cannot open '" << filename << "'." << std::endl;
		return 1;
	}

	std::stringstream buffer;
	buffer << input.rdbuf();
	input.close();
	const std::string content = buffer.str();

	std::ofstream output((filename + ".replace").c_str());
	if (!output.is_open())
	{
		std::cerr << "Error: cannot create '" << filename << ".replace'." << std::endl;
		return 1;
	}

	output << replaceAll(content, s1, s2);
	output.close();

	return 0;
}
