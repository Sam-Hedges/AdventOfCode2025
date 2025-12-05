#include <fstream>
#include <iostream>
#include <string>

struct IdRange
{
	unsigned long long Start;
	unsigned long long End;
};

unsigned long long Pow10(unsigned N)
{
	unsigned long long P = 1;
	while(N--)
		P *= 10;
	return P;
}

bool IsMirror(unsigned long long Val)
{
	int Len					= 0;
	unsigned long long Temp = Val;
	while(Temp > 0)
	{
		Temp /= 10;
		Len++;
	}

	if(Len % 2)
		return false;

	unsigned long long Half	   = Len / 2;
	unsigned long long Divisor = Pow10(Half);

	unsigned long long First  = Val / Divisor;
	unsigned long long Second = Val % Divisor;

	return First == Second;
}

bool IsSequence(unsigned long long Val)
{
	// Count digits
	unsigned long long Tmp = Val;
	int Len				   = 0;
	while(Tmp > 0)
	{
		Tmp /= 10;
		Len++;
	}

	// Try every possible pattern length p
	for(int p = 1; p <= Len / 2; p++)
	{

		if(Len % p != 0)
			continue; // p must divide the total length

		// Compute 10^p
		unsigned long long Mod = 1;
		for(int i = 0; i < p; i++)
			Mod *= 10;

		int Repeats = Len / p;

		// Extract the first chunk (rightmost)
		unsigned long long First = Val % Mod;

		// Check all chunks
		unsigned long long N = Val;
		bool Ok				 = true;

		for(int i = 0; i < Repeats; i++)
		{
			if((N % Mod) != First)
			{
				Ok = false;
				break;
			}
			N /= Mod;
		}

		if(Ok)
			return true; // Found repeating pattern
	}

	return false;
}

int main(int Argc, char **Argv)
{
	int RangesCount = 500;
	IdRange Ranges[500];

	{
		std::string Input; // Temp holder
		std::ifstream InputFile("input.txt");
		if(!InputFile)
		{
			std::cout << "Error in opening file" << std::endl;
		}

		std::getline(InputFile, Input);

		int Iterator = 0;
		size_t Index = 0;
		std::string CurrentCut;
		while(0 < Input.length())
		{
			Index	   = Input.find_last_of("-");
			CurrentCut = Input.substr(Index + 1);
			Input.erase(Index);
			Ranges[Iterator].End = std::stoll(CurrentCut);

			Index = Input.find_last_of(",");
			if(std::string::npos == Index)
			{
				// In the case we've reached the beginning of the input
				Index = 0;
				Input.insert(Input.begin(), ',');
			}
			CurrentCut = Input.substr(Index + 1);
			Input.erase(Index);
			Ranges[Iterator].Start = std::stoll(CurrentCut);

			Iterator++;
		}
		RangesCount = Iterator;

		InputFile.close();
	}

	unsigned long long Result = 0;
	std::string CurrentId, IdFirstHalf, IdSecondHalf;
	size_t Length, Midpoint;

	for(int i = 0; i < RangesCount; i++)
	{
		for(unsigned long long j = Ranges[i].Start; j < Ranges[i].End; j++)
		{
			// if(IsMirror(j))
			// {
			// 	Result += j;
			// }

			if(IsSequence(j))
			{
				Result += j;
			}
		}
	}

	std::cout << Result << std::endl;

	return 0;
}
