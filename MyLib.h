#pragma once
#include <iostream>
#include <string>
#include <iomanip>
#include <vector>
#include "MyLib.h";

using namespace std;

namespace MyInput {

	bool UserChoose(string TitleAppearsOnScreen) {

		bool userChoose;

		cout << TitleAppearsOnScreen << ": ";
		cin >> userChoose;
		cout << endl;

		return userChoose;

	}
	// Function that read positive number from user and return it to call funtion.
	float ReadPositiveNumber(string TitleAppearsOnScreen) {

		float number;

		cout << TitleAppearsOnScreen << ": ";
		cin >> number;
		cout << endl;

		while (cin.fail() || number <= 0) {

		cin.clear();
		cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');


		cout << "Invalid number, please try again: ";
		cin >> number;
		cout << endl;
		}

		return number;
	}
	float ReadLimitedPositiveNumber(string TitleAppearsOnScreen , int From , int To) {

		float number;

		cout << TitleAppearsOnScreen << " (" << From << " - " << To <<")" << ": ";
		cin >> number;
		cout << endl;

		while (cin.fail() || number < From || number > To) {

		cin.clear();
		cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');


		cout << "Invalid number, please try again: ";
		cin >> number;
		cout << endl;
		}

		return number;
	}

	// Function that read positive number (Include Zero) from user and return it to call funtion.
	float ReadPositiveNumberWithZero(string TitleAppearsOnScreen) {

		float number;

		cout << TitleAppearsOnScreen << ": ";
		cin >> number;
		cout << endl;

		while (cin.fail() || number < 0) {

			cin.clear();
			cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');


			cout << "Invalid number, please try again: ";
			cin >> number;
			cout << endl;
		}

		return number;
	}

	// Function that read Text from user and return it to call funtion.
	string ReadText(string TitleAppearsOnScreen) {

		string text;

		cout << TitleAppearsOnScreen << ": ";
	   getline(cin >> ws, text);

		return text;
	}

	// Function that read Char from user and return it to call funtion.
	char ReadChar(string textAppearOnScreen) {


		char letter;
		cout << textAppearOnScreen << " : ";
		cin >> letter;
		cout << endl;

		return letter;
	}

	
}

namespace MyRandom {


	// Return random number.
	// Need  to write :  srand((unsigned)time(NULL)) in main() body;

	int  RandomNum(int from, int to) 
	{
		int randNum = rand() % (to - from + 1) + from;
		return randNum;
	}

}

namespace MyNum{

    // Swap values between tow variables.
	void SwapNum(int& num1, int& num2) {

		int temp = num1;
		num1 = num2;
		num2 = temp;

	}

	//check if passed number is odd.
	bool IsOdd(int number){
	
		return (number % 2 == 1);
	}

	//check if passed number is even.
	bool IsEven(int number){
	
		return (number % 2 == 0);
	}

    // return length of int.
	int Intlength(int num) {

		int intlength = 0;
		int reminder = 0;

		while (num > 0) {

			num = num / 10;

			intlength++;
		}
		return intlength;
	}
	
}

namespace MyArray {


	// Pass Empty int type Array and its length to fill it with random int values.
	void FillArrayWithRandomInt(int Arr[], int ArrayLength) {



		for (int i = 0; i < ArrayLength; i++)
		{
			Arr[i] = MyRandom::RandomNum(1, 100);
		}

		cout << endl;
	}

	// Pass int type Array and its length to return its avarage in float type.
	float AvarageOfNumbersInArray(int arr[100], int arrLength) {

		float Sum = 0;
		float avarage = 0;

		for (int i = 0; i < arrLength; i++) {

			Sum += arr[i];
		}

		avarage = Sum / arrLength;

		return avarage;
	}

	//Shuffle int type array.
	void ShuffleArrayElements(int arr[], int arrlength) {

		for (int i = 0; i < arrlength; i++)
		{
			int index1 = MyRandom::RandomNum(1, arrlength) - 1;
			int index2 = MyRandom::RandomNum(1, arrlength) - 1;

			MyNum::SwapNum(arr[index1], arr[index2]);

		}
	}

	//Print int type array .
	void PrintArray(int arr[100], int arrLength) {

		for (int i = 0; i < arrLength; i++)
			cout << arr[i] << " ";

		cout << "\n";
		cout << "\n";
	}

}

namespace MyVector {

	vector <string> Split(string S1, string delim)
	{
		vector <string> vWords;

		short pos = 0;
		string sword;

		while ((pos = S1.find(delim)) != string::npos)
		{
			sword = S1.substr(0, pos);

			if (sword != "")
			{
				vWords.push_back(sword);
			}

			S1.erase(0, pos + delim.length());
		}

		if (S1 != "")
		{
			vWords.push_back(S1);
		}

		return vWords;
	}
	namespace fillPrint {

		void FillVectorFromTo(vector <int>& vNumber, int from, int to) {

			for (int i = from; i <= to; ++i) {

				vNumber.push_back(i);
			}
		}
		void fill_vector_WithInt(vector <int>& vNumber) {

			char CheckContinue = 'y';

			do {
				vNumber.push_back(MyInput::ReadPositiveNumberWithZero("Please add number to vector"));
				cout << "Do you want to add more number? (Y/N) :  ";
				cin >> CheckContinue;
				cout << endl;


			} while (CheckContinue == 'y' || CheckContinue == 'Y');
		}
		void print_vector_OfInt(vector <int>& vNumber) {

			for (int& number : vNumber) {

				cout << number << endl;
			}
		}
	}
	namespace PopGroup {

		void SafePopBack(vector <int>& vInt) {

			if (!vInt.empty()) {

				vInt.pop_back();
			}
		}
		void SafePopBack(vector <string>& vString) {

			if (!vString.empty()) {

				vString.pop_back();
			}
		}
		void SafePopBack(vector <bool>& vBool) {

			if (!vBool.empty()) {

				vBool.pop_back();
			}
		}
		void SafePopBack(vector <float>& vFloat) {

			if (!vFloat.empty()) {

				vFloat.pop_back();
			}
		}

	}
}

namespace MyReadyValues {

	const double PI = 3.141592653589793;
}

namespace MyFormat {

	void PrintCenter(int TotalSpacelength, string text) {

		int TotalSpace = TotalSpacelength - text.length();

		if (MyNum::IsOdd(TotalSpace))
			TotalSpace++;

		int RightSpace = TotalSpace / 2;
		int LeftSpace = TotalSpace / 2;

		cout << setw(LeftSpace) << "" << text << setw(RightSpace) << "" << "|";
	}
	void PrintCenter(int TotalSpacelength, int number) {

		int TotalSpace = TotalSpacelength - MyNum::Intlength(number);

		if (MyNum::IsOdd(TotalSpace))
			TotalSpace++;

		int RightSpace = TotalSpace / 2;
		int LeftSpace = TotalSpace / 2;

		cout << setw(LeftSpace) << "" << number << setw(RightSpace) << "" << "|";
	}


}

namespace MyChar {

	char Invert_Letter_Case(char letter) {

		if (letter >= 65 && letter <= 90)
			return char(letter + 32);
		else if (letter >= 97 && letter <= 122)
			return char(letter - 32);
		else
			return letter;

	}
	bool IsVowel(char letter) {

		letter = tolower(letter);

		return ((letter == 'a') || (letter == 'i') || (letter == 'u') || (letter == 'e') || (letter == 'o'));

	}


}

namespace MyString {

	string InvertAllLetters_SelectCase(string text , bool Upper) {

		if (Upper) {
			for (char& letter : text) {

				letter = toupper(letter);

			}
			return text;
		}
		else {
			for (char& letter : text) {

				letter = tolower(letter);

			}
			return text;
		}


	}
	string FirstLetterOfEachWord(string S1)
	{
		bool isFirstLetter = true;
		for (short i = 0; i < S1.length(); i++)
		{
			if (S1[i] != ' ' && isFirstLetter)
			{
				S1[i] = S1[i];
			}
			isFirstLetter = (S1[i] == ' ' ? true : false);
		}
		return S1;
	}
	string InvertFirstLetterOfEachWord(string S1 ,bool Upper)
	{
		bool isFirstLetter = true;
	if(Upper)	{
			
			for (short i = 0; i < S1.length(); i++)
			{
				if (S1[i] != ' ' && isFirstLetter)
				{
					S1[i] = toupper(S1[i]);
				}
				isFirstLetter = (S1[i] == ' ' ? true : false);
			}
			return S1;
	}
	else {
		for (short i = 0; i < S1.length(); i++)
		{
			if (S1[i] != ' ' && isFirstLetter)
			{
				S1[i] = tolower(S1[i]);
			}
			isFirstLetter = (S1[i] == ' ' ? true : false);
		}
		return S1;
	}
	}
	string InvertAllStringCase(string text) {

		for (int i = 0; i < text.length(); ++i) {

			text[i] = MyChar::Invert_Letter_Case(text[i]);
		}
		return text;
	}
	string VowelsInString(string text) {

		string Vowels = "";

		int Counter = 0;
		for (int i = 0; i < text.length(); i++) {

			if (MyChar::IsVowel(text[i])) {

				Vowels = Vowels + text[i] + "  ";


			}

		}
		return Vowels;
	}
	string TrimLeft(string text) {


		for (int i = 0; i < text.length(); i++) {

			if (text[i] != ' ')
			{
				return text.substr(i, text.length() - i);
			}


		}

		return "";

	}
	string TrimRight(string text) {


		for (int i = text.length() - 1; i >= 0; i--) {

			if (text[i] != ' ')
			{
				return text.substr(0, i + 1);
			}

		}
		return "";

	}
	string Trim(const string& text) {

		return 	MyString::TrimRight(MyString::TrimLeft(text));
	}
	string JoinString(vector<string> vString, string Delim)
	{
		string text = "";
		for (string s : vString) {

			text = text + s + Delim;
		}
		return text.substr(0, text.length() - Delim.length());
	}
	string JoinString(string arrString[], int arrLength, string Delim)
	{

		string text = "";
		for (int i = 0; i < arrLength; i++) {

			text = text + arrString[i] + Delim;
		}
		return text.substr(0, text.length() - Delim.length());
	}
	void PrintEachSingleWord(string S1)
	{
		short pos = 0;
		string delim = " ";
		string sword;

		while ((pos = S1.find(delim)) != string::npos)
		{
			sword = S1.substr(0, pos);

			if (sword != "")
			{
				cout << sword << endl;
			}

			S1.erase(0, pos + delim.length());
		}

		if (S1 != "")
		{
			cout << S1 << endl;
		}
	}
	int CountCapitalLettersOfString(string text) {

		int Counter = 0;

		for (int i = 0; i < text.length(); ++i) {

			if (isupper(text[i]))
				++Counter;
		}

		return Counter;
	}
	int CountSmallLettersOfString(string text) {

		int Counter = 0;

		for (int i = 0; i < text.length(); ++i) {

			if (islower(text[i]))
				++Counter;
		}

		return Counter;
	}
	int CountSpecificLetterInText(string text, char letter, bool CaseSensitive = true) {

		int Counter = 0;

		for (int i = 0; i < text.length(); i++)
		{
			if (CaseSensitive) {
				if (text[i] == letter)
				{
					Counter++;
				}
			}
			else if (tolower(text[i]) == tolower(letter)) {

				Counter++;
			}

		}

		return Counter;

	}
	int CountVowel(string text) {

		int Counter = 0;
		for (int i = 0; i < text.length(); i++) {

			if (MyChar::IsVowel(text[i])) {

				Counter++;
			}

		}
		return Counter;
	}
	int CountEachSingleWord(string S1)
	{
		short counter = 0;
		short pos = 0;
		string delim = " ";
		string sword;

		while ((pos = S1.find(delim)) != string::npos)
		{
			sword = S1.substr(0, pos);

			if (sword != "")
			{
				counter++;
			}

			S1.erase(0, pos + delim.length());
		}

		if (S1 != "")
		{
			counter++;
		}

		return counter;
	}
	string ReverseWords(string text) {


		string words = "";

		vector <string> vWords = MyVector::Split(text, " ");

		vector<string>::iterator iter = vWords.end();

		while (iter != vWords.begin()) {


			iter--;
			words += *iter + " ";

		}




		return words.substr(0, words.length() - 1);
	}
	string ReplaceWordsInString(string text, string ReplacedWord, string NewWord) {

		short pos;

		while ((pos = text.find(ReplacedWord)) != string::npos) {

			text = text.replace(pos, ReplacedWord.length(), NewWord);
		}
		return text;

	}
	string RemovePunctuationsFromString(string S1)
	{
		string S2 = "";
		for (short i = 0; i < S1.length(); i++)
		{
			if (!ispunct(S1[i]))
			{
				S2 += S1[i];
			}
		}
		return S2;
	}
}
