#include <iostream>
#include <string>
#include <cstdlib>
#include <cmath>
using namespace std;

enum enChoice { stone = 1, paper = 2, scissors = 3 };
enum enWinner { player1 = 1, computer = 2, draw = 3 };

struct stRoundInfo {
	short RoundNumber = 0;
	enChoice player1Choice;
	enChoice computerChoice;
	enWinner winner;
	string winnerName;
};
struct stGameResult {
	short GameRounds = 0;
	short playerWonTimes = 0;
	short computerWonTimes = 0;
	short drawTimes = 0;
	enWinner winner;
	string winnerName = "";
};

int RandomNumber(int from, int to) {
	return rand() % (to - from + 1) + from;
}

short HowManyRounds() {
	short howManyRounds;
	do {
		cout << "How Many Rounds 1 to 10 ? \n";
		cin >> howManyRounds;
	} while (howManyRounds < 1 || howManyRounds>10);
	return howManyRounds;
}

enChoice ReadPlayerChoice() {
	short playerChoice = 0;
	do
	{
		cout << "\nYour Choice :[1]:Stone,  [2]:Paper,  [3]:Scissors ? ";
		cin >> playerChoice;
	} while (playerChoice < 1 || playerChoice>3);

	return (enChoice)playerChoice;
}

string ChoiceName(enChoice Choice) {
	string arrChoice[3] = { "Stone","Paper","Scissors" };
	return arrChoice[Choice - 1];
}

enChoice GetComputerChoice() {
	return (enChoice)RandomNumber(1, 3);
}

enWinner RoundWinner(stRoundInfo RoundInfo) {
	if (RoundInfo.player1Choice == RoundInfo.computerChoice)
		return enWinner::draw;

	switch (RoundInfo.player1Choice) {
	case enChoice::paper:
		if (RoundInfo.computerChoice == enChoice::scissors)
		{
			return enWinner::computer;
			break;
		}
	case enChoice::scissors:
		if (RoundInfo.computerChoice == enChoice::stone) {
			return enWinner::computer;
			break;
		}
	case enChoice::stone:
		if (RoundInfo.computerChoice == enChoice::paper)
		{
			return enWinner::computer;
			break;
		}
	}

	return enWinner::player1;
}

string WinnerName(enWinner Winner) {
	string arrWinner[3] = { "Player 1","Computer","No Winner" };
	return arrWinner[Winner - 1];

}

void ScreenColorOfWinner(enWinner winner) {
	if (winner == enWinner::player1) {
		system("color 2F");
	}
	else if (winner == enWinner::computer) {
		system("color 4f");
		cout << "\a";
	}
	else
		system("color 6F");
}

void PrintRoundResult(stRoundInfo RoundInfo) {

	cout << "_______________Round [" << RoundInfo.RoundNumber << "]_______________";
	cout << "\nPlayer1 Choice  : " << ChoiceName(RoundInfo.player1Choice);
	cout << "\nComputer Choice : " << ChoiceName(RoundInfo.computerChoice);
	cout << "\nRound Winner    : " << RoundInfo.winnerName;
	cout << "\n______________________________________________\n\n";
	ScreenColorOfWinner(RoundInfo.winner);

}

enWinner GameWinner(short countPlayerWon, short countComputerWon) {
	if (countPlayerWon > countComputerWon)
		return enWinner::player1;
	else if (countComputerWon > countPlayerWon)
		return enWinner::computer;
	else return enWinner::draw;
}

string Tabs(short numberOfTabs) {
	string t = "";
	for (int i = 0; i < numberOfTabs; i++) {
		t = t + "\t";
	}
	return t;
}

void ShowGameOverScreen() {

	cout << Tabs(2) << "_____________________________________________\n";
	cout << Tabs(2) << "          +++G a m e O v e r+++ \n";
	cout << Tabs(2) << "_____________________________________________\n";
	cout << Tabs(2) << "________________[Game Results]_______________\n";
}

void PrintFinalGameResults(stGameResult GameResults) {
	cout << Tabs(2) << "Game Rounds         : " << GameResults.GameRounds << "\n";
	cout << Tabs(2) << "Player1 Won Times   : " << GameResults.playerWonTimes << "\n";
	cout << Tabs(2) << "Coumputer Won Times : " << GameResults.computerWonTimes << "\n";
	cout << Tabs(2) << "Draw Times          : " << GameResults.drawTimes << "\n";
	cout << Tabs(2) << "Final Winner	    : " << WinnerName(GameResults.winner) << "\n";
	cout << Tabs(2) << "_____________________________________________\n";
	ScreenColorOfWinner(GameResults.winner);
}

stGameResult FillGameResults(short NumOfRounds, short CountPlayerWon, short countComputerWon, short CountDraw) {
	stGameResult GameResults;
	GameResults.GameRounds = NumOfRounds;
	GameResults.playerWonTimes = CountPlayerWon;
	GameResults.computerWonTimes = countComputerWon;
	GameResults.drawTimes = CountDraw;
	GameResults.winner = GameWinner(CountPlayerWon, countComputerWon);

	return GameResults;
}

stGameResult PlayGame(short HowManyRounds) {
	stRoundInfo RoundInfo;
	short countPlayerWon = 0, countComputerWon = 0, countDraw = 0;

	for (short GameRound = 1; GameRound <= HowManyRounds; GameRound++) {

		cout << "\nRound[" << GameRound << "] begins : \n";

		RoundInfo.RoundNumber = GameRound;
		RoundInfo.player1Choice = ReadPlayerChoice();
		RoundInfo.computerChoice = GetComputerChoice();
		RoundInfo.winner = RoundWinner(RoundInfo);
		RoundInfo.winnerName = WinnerName(RoundInfo.winner);

		if (RoundInfo.winner == enWinner::computer)
			countComputerWon++;
		else if (RoundInfo.winner == enWinner::player1)
			countPlayerWon++;
		else
			countDraw++;

		PrintRoundResult(RoundInfo);
	}
	return FillGameResults(HowManyRounds, countPlayerWon, countComputerWon, countDraw);

}

void ResetScreen() {
	system("cls");
	system("color 0F");
}

void StartGame() {
	char PlayAgain = 'Y';
	do {
		ResetScreen();
		stGameResult GameResult = PlayGame(HowManyRounds());
		ShowGameOverScreen();
		PrintFinalGameResults(GameResult);
		cout << "\nDo You want To Play Again ? Y/N? ";
		cin >> PlayAgain;

	} while (PlayAgain == 'y' || PlayAgain == 'Y');

}

int main()
{
	srand((unsigned)time(NULL));
	StartGame();
}

