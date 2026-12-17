#include<iostream>
#include<string>
#include<cmath>
#include<cstdlib>
#include<ctime>
using namespace std;
enum enGameChoice {      
	Stone = 1, Paper = 2, Scissors = 3
};
enum enWinner
{
	Player1 = 1, Computer = 2, Draw = 3
};
struct stRoundInfo
{
	int RoundNumber = 0;
	enGameChoice Player1Choice, ComputerChoice;
	enWinner Winner;
	string WinnerName = "";
};
struct stGameResults
{
	int GameRounds = 0, Player1WinTimes=0, ComputerWinTimes=0, DrawTimes=0;
	enWinner GameWinner;
	string WinnerName = "";
};
int RandomNumber(int from, int to)
{
	int number = rand() % (to - from + 1) + from;
	return number;
}
enGameChoice GetComputerChoice()
{
	return (enGameChoice(RandomNumber(1, 3)));
}
enGameChoice ReadPlayer1Choice()
{
	int choice;
	do
	{
		cout << "choice [1]:Stone, [2]:Paper, [3]:Scissors?";
		cin >> choice;
	} while (choice<1|| choice>3);
	return enGameChoice(choice);
}
enWinner WhoWonTheRound(stRoundInfo RoundInfo)
{
	if (RoundInfo.ComputerChoice == RoundInfo.Player1Choice)
	{
		return enWinner::Draw;
	}
	switch (RoundInfo.Player1Choice)
	{
	case enGameChoice::Stone:
		if (RoundInfo.ComputerChoice == enGameChoice::Scissors)
		{
			return enWinner::Player1;
		}
		else if(RoundInfo.ComputerChoice == enGameChoice::Paper)
		{
			return enWinner::Player1;
		}
		else
		{
			return enWinner::Computer;
		}
	case enGameChoice::Paper:
		if (RoundInfo.ComputerChoice == enGameChoice::Stone)
		{
			return enWinner::Computer;
		}
		else if (RoundInfo.ComputerChoice == enGameChoice::Scissors)
		{
			return enWinner::Computer;
		}
	case enGameChoice::Scissors:
		if (RoundInfo.ComputerChoice == enGameChoice::Stone)
		{

			return enWinner::Computer;
		}
		else if (RoundInfo.ComputerChoice == enGameChoice::Paper)
		{
			return enWinner::Player1;
		}
		else
		{
			return enWinner::Draw;
		}
	}
	return enWinner::Draw;
}
string ChoiceName(enGameChoice Choice)
{
	if (Choice==enGameChoice::Stone)
	{
		return  "Stone";
	}
	else if (Choice == enGameChoice::Paper)
	{
		return "paper";
	}
	else
	{
		return "Scissors ";
	}
}
string WinnerName(enWinner Winner)
{
	if (Winner == enWinner::Computer)
	{
		return "Computer";
    }
	else if (Winner == enWinner::Player1)
	{
		return "Player1";
	}
	else
	{
		return "No Winner";
	}
}
void SetWinnerScreenColor(enWinner Winner)
{
	if (Winner == enWinner::Player1)
	{
		system("color 2F");
	}
	else if(Winner == enWinner::Computer)
	{
		system("color 4F");
		cout << "\a ";
	}
	else
	{
		system("color 6F");
	}
}
void PrintRoundResults(stRoundInfo RoundInfo)
{
	cout << "\n____________Round [" << RoundInfo.RoundNumber << "] ____________\n\n";
	cout<<" Computer Choice: ["<< ChoiceName(RoundInfo.ComputerChoice)<<"]"<<endl;;
	cout << "Player1 Choice: [ " << ChoiceName(RoundInfo.Player1Choice) << "]" << endl;
	cout<<"Round Winner: ["<< (RoundInfo.WinnerName)<< "]" << endl;
	cout << "_________________________________________\n" << endl;
}
enWinner WhoWonTheGame(short Player1WinTimes, short ComputerWinTimes)
{
	if (Player1WinTimes > ComputerWinTimes)
	{
		return enWinner::Player1;
	}
	else if (Player1WinTimes < ComputerWinTimes)
	{
		return enWinner::Computer;
	}
	else
	{
		 return enWinner::Draw;
	}
}
stGameResults FillGameResults(short HowManyRounds, short Player1WinTimes, short ComputerWinTimes, short DrawTimes)
{
	stGameResults GameResults;
	GameResults.GameRounds= HowManyRounds;
	GameResults.Player1WinTimes = Player1WinTimes;
	GameResults.ComputerWinTimes = ComputerWinTimes;
	GameResults.DrawTimes = DrawTimes;
	GameResults.GameWinner = WhoWonTheGame(Player1WinTimes, ComputerWinTimes);
	GameResults.WinnerName = WinnerName(GameResults.GameWinner);
	return GameResults;

}
stGameResults PlayGame(short HowManyRounds)
{
	stRoundInfo RoundInfo;
	short Player1WinTimes = 0, ComputerWinTimes = 0, DrawTimes = 0;

	for (short GameRound = 1; GameRound <= HowManyRounds; GameRound++)
	{
		cout << "\nRound [" << GameRound << "] begins:\n";
		RoundInfo.RoundNumber = GameRound;
		RoundInfo.Player1Choice = ReadPlayer1Choice();
		RoundInfo.ComputerChoice = GetComputerChoice();
		RoundInfo.Winner = WhoWonTheRound(RoundInfo);
		RoundInfo.WinnerName = WinnerName(RoundInfo.Winner);

		if (RoundInfo.Winner == enWinner::Player1)
			Player1WinTimes++;
		else if (RoundInfo.Winner == enWinner::Computer)
			ComputerWinTimes++;
		else
			DrawTimes++;

		SetWinnerScreenColor(RoundInfo.Winner);
		PrintRoundResults(RoundInfo);
	}

	return FillGameResults(HowManyRounds, Player1WinTimes, ComputerWinTimes, DrawTimes);
}
void PrintGameResults(stGameResults GameResults)
{
	cout << "\n_______________________________________________________\n\n";
	cout << "                 +++ G a m e  O v e r +++\n";
	cout << "_______________________________________________________\n\n";
	cout << "__________________ [ Game Results ] ___________________\n\n";
	cout << "Game Rounds        : " << GameResults.GameRounds << endl;
	cout << "Player1 won times  : " << GameResults.Player1WinTimes << endl;
	cout << "Computer won times : " << GameResults.ComputerWinTimes << endl;
	cout << "Draw times         : " << GameResults.DrawTimes << endl;
	cout << "Final Winner       : " << GameResults.WinnerName << endl;
	cout << "_______________________________________________________\n" << endl;
}
short ReadHowManyRounds()
{
	short HowManyRounds = 1;
	do
	{
		cout << "How Many Rounds 1 to 10 ? \n";
		cin >> HowManyRounds;
	} while (HowManyRounds < 1 || HowManyRounds > 10);

	return HowManyRounds;
}

void ResetScreen()
{
	system("cls");
	system("color 07");
}

void StartGame()
{
	char PlayAgain = 'Y';

	do
	{
		ResetScreen();
		stGameResults GameResults = PlayGame(ReadHowManyRounds());
		PrintGameResults(GameResults);

		cout << endl << "Do you want to play again? Y/N? ";
		cin >> PlayAgain;

	} while (PlayAgain == 'Y' || PlayAgain == 'y');
}
int main()
{
	srand((unsigned)time(NULL));
	StartGame();
	
	return 0;
}

