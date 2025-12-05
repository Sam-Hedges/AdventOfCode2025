#include <fstream>
#include <iostream>
#include <string>

unsigned long long RecursivelyBuildOutput(std::string Bank, int Offset, int PrevDigitPos,
										  bool FirstDigit, unsigned long long HighestResult)
{
	unsigned long long CurrentResult = 0;
	size_t DigitPos;
	char Digit;

	if(FirstDigit)
	{
		DigitPos = PrevDigitPos;
		Digit	 = Bank[DigitPos];

		for(int j = 1; j < Bank.length() - (Offset - 1); j++)
		{
			if(Digit == '9')
				break;

			if(Bank[j] > Digit)
			{
				Digit	 = Bank[j];
				DigitPos = j;
			}
		}
	}
	else
	{
		DigitPos = PrevDigitPos + 1;
		Digit	 = Bank[DigitPos];

		for(int j = DigitPos + 1; j < Bank.length(); j++)
		{
			if(Offset == 1)
			{
			}
			else
			{
				CurrentResult =
					(std::stoll(Bank.substr(j, 1)) * pow(10, Offset)) +
					RecursivelyBuildOutput(Bank, Offset - 1, DigitPos, false, HighestResult);
			}

			if(CurrentResult > HighestResult)
			{
				HighestResult = CurrentResult;
			}

			if(Bank[j] > Digit)
			{
				Digit	 = Bank[j];
				DigitPos = j;
			}
		}
	}

	std::string sDigit(1, Digit);

	HighestResult += std::stoll(sDigit) * pow(10, Offset);

	Offset--;

	if(Offset == 1)
	{
		return HighestResult;
	}
	else
	{
		return HighestResult + RecursivelyBuildOutput(Bank, Offset, DigitPos, false);
	}
}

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

	unsigned long long Result = 0;
	int NumberOfBatteries	  = 12;
	// char FirstDigit, SecondDigit;
	// size_t FirstDigitPos, SecondDigitPos;

	for(int i = 0; i < BanksCount; i++)
	{
		Result += RecursivelyBuildOutput(Banks[i], NumberOfBatteries, 0, false);

		// FirstDigitPos = 0;
		// FirstDigit	  = Banks[i][0];
		// for(int j = 1; j < Banks[i].length() - 1; j++)
		// {
		// 	if(FirstDigit == '9')
		// 		break;
		//
		// 	if(Banks[i][j] > FirstDigit)
		// 	{
		// 		FirstDigit	  = Banks[i][j];
		// 		FirstDigitPos = j;
		// 	}
		// }
		//
		// SecondDigitPos = FirstDigitPos + 1;
		// SecondDigit	   = Banks[i][SecondDigitPos];
		// for(int j = SecondDigitPos + 1; j < Banks[i].length(); j++)
		// {
		// 	if(SecondDigit == '9')
		// 		break;
		//
		// 	if(Banks[i][j] > SecondDigit)
		// 	{
		// 		SecondDigit	   = Banks[i][j];
		// 		SecondDigitPos = j;
		// 	}
		// }
		//
		// std::string First(1, FirstDigit);
		// std::string Second(1, SecondDigit);
		// Result += (std::stoi(First) * 10) + std::stoi(Second);
	}

	std::cout << Result << std::endl;

	return 0;
}
