
#include <iostream>
#include<cstdlib>
#include<string>
using namespace std;

enum EnGameChoice{stone=1,paper=2,scissors=3};

enum EnWinner{player=1,computer=2,draw=3};

struct StRoundInfo
{
	short numberofround=0;
	EnGameChoice playerchoice;
	EnGameChoice computerchoice;
	EnWinner winner;
	string winnername = "";
};

struct StGameResults
{
	short gamerounds=0;
	short playerwintimes=0;
	short computerwintimes=0;
	short drawtimes=0;
	EnWinner gamewinner;
	string gamewinnername = "";
};

 int Randomnumber(int from, int to)
{
	int randnum;
	randnum = rand() % (to - from + 1) + from;
	return randnum;
}

EnGameChoice PlayerChoice()
{
	short choice;
	do
	{
		cout << "plz enter your choice: [1]:stone, [2]:paper, [3]:scissors" << endl;
		cin >> choice;

	} while (choice < 1 || choice>10);
	return (EnGameChoice)choice;
}

EnGameChoice ComputerChoice()
{
	return (EnGameChoice)Randomnumber(1, 3);
}

short HowManyRounds()
{
	short numberofrounds=0;
	do
	{
		cout << "how many rounds  1 to 10 " << endl;
		cin >> numberofrounds;

	} while (numberofrounds < 1 || numberofrounds>10);
	return numberofrounds;
}

EnWinner WhoWonTheRound(StRoundInfo RoundInfo)
{
	if (RoundInfo.playerchoice == RoundInfo.computerchoice)
	{
		return EnWinner::draw;
	}
	switch (RoundInfo.playerchoice)
	{
	case EnGameChoice::stone:
		if (RoundInfo.computerchoice == EnGameChoice::paper)
		{
			return EnWinner::computer;
		}
			break;
		
	case EnGameChoice::paper:
		if (RoundInfo.computerchoice == EnGameChoice::scissors)
		{
			return EnWinner::computer;
		}
		break;
	case EnGameChoice::scissors:
		if (RoundInfo.computerchoice == EnGameChoice::stone)
		{
			return EnWinner::computer;
		}
		break;
	}
	return EnWinner::player;
}

string WinnerName(EnWinner winner)
{
	string arrwinnername[3] = { "player 1","computer","no winner" };
	return arrwinnername[winner - 1];
}

string ChoiceName(EnGameChoice choice)
{
	string arrchoicename[3]={"stone","paper","scissors"};
	return arrchoicename[choice - 1];
}

void SetScreenColor(EnWinner winner)
{
	switch (winner)
	{
	case EnWinner::player:
		system("color 2F");
			break;
		case EnWinner::computer:
			system("color 4F");
			cout << "\a";
			break;
		default:
			system("color 6F");
	}

}

void PrintRoundsResults(StRoundInfo RoundInfo)
{
	cout << "______________________Round[" << RoundInfo.numberofround << "] ___________________" << endl << endl;
	cout << "player 1 choice: " << ChoiceName(RoundInfo.playerchoice) << endl;
	cout << "computer choice: " << ChoiceName(RoundInfo.computerchoice) << endl;
	cout << "Round winner   : " << RoundInfo.winnername << endl;
	cout << "____________________________________________________________________________________" << endl << endl;
	SetScreenColor(RoundInfo.winner);
}

EnWinner WhoWonTheGame(short player1wintimes, short computerwintimes)
{
	if (player1wintimes > computerwintimes)
		return EnWinner::player;
	else if (player1wintimes < computerwintimes)
		return EnWinner::computer;
	else
		return EnWinner::draw;
}

StGameResults FillGameResults(short numberofrounds,short player1wintimes,short computerwintimes,short drawtimes)
{
	StGameResults GameResults;

	GameResults.gamerounds = numberofrounds;
	GameResults.playerwintimes = player1wintimes;
	GameResults.computerwintimes = computerwintimes;
	GameResults.drawtimes = drawtimes;
	GameResults.gamewinner = WhoWonTheGame(player1wintimes, computerwintimes);
	GameResults.gamewinnername = WinnerName(GameResults.gamewinner);

	return GameResults;

}

StGameResults PlayGame(short numberofrounds)
{
	short player1wintimes = 0, computerwintimes = 0, drawtimes = 0;
	StRoundInfo RoundInfo;

	for (int Round = 1; Round <= numberofrounds; Round++)
	{
		RoundInfo.numberofround = Round;
		RoundInfo.playerchoice = PlayerChoice();
		RoundInfo.computerchoice = ComputerChoice();
		RoundInfo.winner = WhoWonTheRound(RoundInfo);
		RoundInfo.winnername = WinnerName(RoundInfo.winner);

		if (RoundInfo.winner == EnWinner::player)
			player1wintimes++;
		else if (RoundInfo.winner == EnWinner::computer)
			computerwintimes++;
		else
			drawtimes++;

		PrintRoundsResults(RoundInfo);
	}
	return FillGameResults(numberofrounds, player1wintimes, computerwintimes, drawtimes);

}

string Tabs(short numberoftabs)
{
	string t = "";
	for (int i = 0; i < numberoftabs; i++)
	{
		t = t + "\t";
		cout << t;
	}
	return t;
}

void ShowGameOverScreen()
{
	cout << "__________________________________________________________________________________" << endl << endl;
	cout << "                              +++ Game Over +++                               " << endl;
	cout<< "__________________________________________________________________________________" << endl << endl;
}

void ShowFinalGameResults(StGameResults GameResults)
{
	cout << "__________________________|Game Results ]_______________________________" << endl << endl;
	cout << "Game Rounds        :" << GameResults.gamerounds << endl;
	cout << "player 1 win times :" << GameResults.playerwintimes << endl;
	cout << "computer win times :" << GameResults.computerwintimes << endl;
	cout << "draw times         :" << GameResults.drawtimes << endl;
	cout << "Final winner       :" << GameResults.gamewinnername << endl;

	SetScreenColor(GameResults.gamewinner);
}

void ResetGame()
{
	system("cls");
	system("color 0F");
}

void StartGame()
{
	char playagain = 'y';

	do
	{
		ResetGame();
		StGameResults GameResults = PlayGame(HowManyRounds());
		ShowGameOverScreen();
		ShowFinalGameResults(GameResults);

		cout << "do you want to play again? Y/N ?" << endl;
		cin >> playagain;
	} while (playagain == 'y' || playagain == 'Y');
}
int main()
{

	srand((unsigned)time(NULL));
	StartGame();

	return 0;
}