#include <fstream>
#include <iostream>
#include <string>

void Tick(int *Result, int *CurrentValue, int *NewValue)
{
	for(int i = 0; i < abs(*NewValue); i++)
	{
		*CurrentValue += *NewValue / abs(*NewValue);

		if(99 < *CurrentValue)
		{
			*CurrentValue = 0;
		}

		if(0 > *CurrentValue)
		{
			*CurrentValue = 99;
		}

		if(*CurrentValue == 0)
		{
			(*Result)++;
		}
	}
}

int main(int Argc, char **Argv)
{
	int Result = 0;

	int InstructionsCount = 10000;
	std::string Instructions[10000];
	int Values[10000];

	{
		std::string Input; // Temp holder
		std::ifstream InputFile("input.txt");
		if(!InputFile)
		{
			std::cout << "Error in opening file" << std::endl;
		}

		int Iterator = 0;
		while(std::getline(InputFile, Input))
		{
			Instructions[Iterator] = Input;
			Iterator++;
		}
		InstructionsCount = Iterator;

		InputFile.close();
	}

	int Sign;
	for(int i = 0; i < InstructionsCount; i++)
	{
		if(Instructions[i].front() == 'R')
		{
			Sign = 1;
		}
		else
		{
			Sign = -1;
		}

		Instructions[i].erase(0, 1);

		Values[i] = std::stoi(Instructions[i]) * Sign;
	}

	int CurrentValue = 50;
	for(int i = 0; i < InstructionsCount; i++)
	{
		Tick(&Result, &CurrentValue, &Values[i]);
	}

	std::cout << Result << std::endl;

	return 0;
}
