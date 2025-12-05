#include <fstream>
#include <iostream>
#include <string>

int main(int Argc, char **Argv)
{
	int BanksCount = 1000;
	std::string Banks[1000];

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
			Banks[Iterator] = Input;
			Iterator++;
		}
		BanksCount = Iterator;
		InputFile.close();
	}

	int Result = 0;
	char FirstDigit, SecondDigit;
	size_t FirstDigitPos, SecondDigitPos;

	for(int i = 0; i < BanksCount; i++)
	{
		FirstDigitPos = 0;
		FirstDigit	  = Banks[i][0];
		for(int j = 1; j < Banks[i].length() - 1; j++)
		{
			if(FirstDigit == '9')
				break;

			if(Banks[i][j] > FirstDigit)
			{
				FirstDigit	  = Banks[i][j];
				FirstDigitPos = j;
			}
		}

		SecondDigitPos = FirstDigitPos + 1;
		SecondDigit	   = Banks[i][SecondDigitPos];
		for(int j = SecondDigitPos + 1; j < Banks[i].length(); j++)
		{
			if(SecondDigit == '9')
				break;

			if(Banks[i][j] > SecondDigit)
			{
				SecondDigit	   = Banks[i][j];
				SecondDigitPos = j;
			}
		}

		std::string First(1, FirstDigit);
		std::string Second(1, SecondDigit);
		Result += (std::stoi(First) * 10) + std::stoi(Second);
	}

	std::cout << Result << std::endl;

	return 0;
}
