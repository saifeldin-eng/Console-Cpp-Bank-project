#include <iostream>
#include <fstream>
#include <string>
#include <vector>2
#include <iomanip>
#include "MyLib.h"
using namespace std;

string ClientsFileName = "Clients.txt";

enum enMainScreenComponents
{
	ShowClientList = 1
	, AddNewClient
	, DeleteClient
	, UpdateClientInfo
	, FindClient
	, Transactions
	, Exit

};

enum enTransactionsScreenComponents {
	Diposit = 1
	, Withdraw
	, TotalBalances
	, MainMenu
};

struct stClient {

	string AccountNumber;
	string PINCode;
	string ClientName;
	string PhoneNumber;
	double AccountBalance;
	bool MarkToDelete = false;

};

stClient ConvertClientDataLineToRecord(string line, string Delim = "#//#") {

	stClient ClientRecord;

	vector <string> vRecord = MyVector::Split(line, Delim);

	ClientRecord.AccountNumber = vRecord.at(0);
	ClientRecord.PINCode = vRecord.at(1);
	ClientRecord.ClientName = vRecord.at(2);
	ClientRecord.PhoneNumber = vRecord.at(3);
	ClientRecord.AccountBalance = stod(vRecord.at(4));

	return ClientRecord;

}

string ConvertRecordToClientDataLine(stClient Client, string Delim = "#//#") {

	string ClientDataLine = "";

	ClientDataLine += Client.AccountNumber + Delim;
	ClientDataLine += Client.PINCode + Delim;
	ClientDataLine += Client.ClientName + Delim;
	ClientDataLine += Client.PhoneNumber + Delim;
	ClientDataLine += to_string(Client.AccountBalance);

	return ClientDataLine;
}

vector <stClient> LoadClientsRecordFromFile(string ClientsFileName) {

	vector <stClient> vClientRecord;
	fstream ClientsFile;

	ClientsFile.open(ClientsFileName, ios::in);

	if (ClientsFile.is_open()) {

		string line;

		while (getline(ClientsFile, line)) {

			if (!line.empty())
				vClientRecord.push_back(ConvertClientDataLineToRecord(line));
		}
		ClientsFile.close();
	}
	return vClientRecord;
}

void LoadClientsRecordToFile(vector <stClient>& vClientRecord, string& ClientsFileName) {

	fstream ClientsFile;

	ClientsFile.open(ClientsFileName, ios::out);

	if (ClientsFile.is_open()) {

		for (stClient& Record : vClientRecord) {

			if (Record.MarkToDelete == false)
			{
				ClientsFile << ConvertRecordToClientDataLine(Record) << endl;
			}


		}

		ClientsFile.close();
	}
}

stClient NewClientRecord(string AccountNumber) {

	stClient NewClient;

	NewClient.AccountNumber = AccountNumber;

	cout << "\nEnter PIN Code: ";
	getline(cin >> ws, NewClient.PINCode);
	cout << endl;
	cout << "Enter Client Name: ";
	getline(cin, NewClient.ClientName);
	cout << endl;
	cout << "Enter Phone Number: ";
	getline(cin, NewClient.PhoneNumber);
	cout << endl;
	cout << "Enter Account Balance: ";
	cin >> NewClient.AccountBalance;
	cout << endl;
	cout << endl;

	return NewClient;
}

bool FindClientByAccountNumber(vector <stClient>& vClientRecord, string& AccountNumber, stClient& Client) {

	for (stClient& C : vClientRecord) {

		if (C.AccountNumber == AccountNumber)
		{
			Client = C;
			return true;
		}

	}
	return false;
}

void ShowTransactionsScreen() {

	cout << "=======================================\n";
	cout << "\t   Transactions Menu Screen\n";
	cout << "=======================================\n";
	cout << "     [1] Diposit.\n";
	cout << "     [2] Withdraw.\n";
	cout << "     [3] TotalBalances.\n";
	cout << "     [4] MainMenu.\n";
	cout << "=======================================\n";
}

void ShowMainMenuScreen() {

	cout << "=======================================\n";
	cout << "\t    Main Menu Screen\n";
	cout << "=======================================\n";
	cout << "     [1] Show Client List.\n";
	cout << "     [2] Add New Client.\n";
	cout << "     [3] Delete Client.\n";
	cout << "     [4] Update Client Info.\n";
	cout << "     [5] Find Client.\n";
	cout << "     [6] Transactions.\n";
	cout << "     [7] Exit.\n";
	cout << "=======================================\n";

}

void ShowServiceScreen(string ServiceName) {

	cout << "\n-------------------------------------\n";
	cout << "\t" << ServiceName;
	cout << "\n-------------------------------------\n\n";

}

void BackMessage(string BackTo) {

	cout << "Press Any Key To Go Back To " << BackTo << "...";
	system("pause > 0");
}

void ShowClientRecord(stClient& Client) {

	cout << "\n\nThe following is client data: \n\n";
	cout << " Account number: " << Client.AccountNumber << endl;
	cout << " PIN Code: " << Client.PINCode << endl;
	cout << " Client name: " << Client.ClientName << endl;
	cout << " Phone number: " << Client.PhoneNumber << endl;
	cout << " Account balance: " << Client.AccountBalance << endl;
}

void ShowClientsList(vector <stClient>& vClientRecord) {

	system("cls");

	cout << "\t\t\t    Client List (" << vClientRecord.size() << ") Clients\n";
	cout << "-----------------------------------------------------------------------------\n";
	cout << "|" << left << setw(15) << "Account Number";
	cout << "|" << left << setw(15) << "PIN Code";
	cout << "|" << left << setw(20) << "Client Name";
	cout << "|" << left << setw(15) << "Phone";
	cout << "|" << left << setw(15) << "Balance" << endl;
	cout << "-----------------------------------------------------------------------------\n";



	for (stClient& Clinet : vClientRecord) {

		cout << "|" << left << setw(15) << Clinet.AccountNumber;
		cout << "|" << left << setw(15) << Clinet.PINCode;
		cout << "|" << left << setw(20) << Clinet.ClientName;
		cout << "|" << left << setw(15) << Clinet.PhoneNumber;
		cout << "|" << left << setw(15) << Clinet.AccountBalance;
		cout << endl;
	}
	cout << "-----------------------------------------------------------------------------\n\n\n";

	BackMessage("main menu");
}

void ShowTotalBalances(vector <stClient>& vClientRecord) {

	double Balances = 0;

	system("cls");

	cout << "\t\t\t Client List (" << vClientRecord.size() << ") Clients\n";
	cout << "-----------------------------------------------------------------------------\n";
	cout << "|" << left << setw(15) << "Account Number";
	cout << "|" << left << setw(20) << "Client Name";
	cout << "|" << left << setw(15) << "Balance" << endl;
	cout << "-----------------------------------------------------------------------------\n";



	for (stClient& Clinet : vClientRecord) {

		Balances += Clinet.AccountBalance;

		cout << "|" << left << setw(15) << Clinet.AccountNumber;
		cout << "|" << left << setw(20) << Clinet.ClientName;
		cout << "|" << left << setw(15) << Clinet.AccountBalance;
		cout << endl;
	}
	cout << "-----------------------------------------------------------------------------\n\n";

	cout << "Total Balances Amount: " << Balances << endl << endl;
	BackMessage("Transaction menu");
}

void AddNewClientToFile(stClient Client, string& ClientsFileName) {

	fstream MyFile;

	MyFile.open(ClientsFileName, ios::out | ios::app);

	if (MyFile.is_open()) {

		MyFile << ConvertRecordToClientDataLine(Client) << endl;;

		MyFile.close();
	}

}

bool AddNewClient_Service(vector <stClient>& vClientRecord) {

	system("cls");

	ShowServiceScreen("Add New Client Screen");

	stClient Client;

	string AccountNumber = MyInput::ReadText("Enter Client Account Number");

	while (FindClientByAccountNumber(vClientRecord, AccountNumber, Client)) {

		cout << "\n\nThe client with number (" << AccountNumber << ") is already exit.\n";

		if (tolower(MyInput::ReadChar("\nDo you want to try again? (Y/N)")) == 'y') {

			AccountNumber = MyInput::ReadText("Try another account number");
		}
		else {

			return false;
		}
	}
	Client = NewClientRecord(AccountNumber);
	vClientRecord.push_back(Client);
	AddNewClientToFile(Client, ClientsFileName);

	cout << "Client (" << AccountNumber << ") added succesfully\n\n";

	BackMessage("main menu");
	return true;
}

void MarkClientToDeleteByAccountNumber(vector <stClient>& vClientRecord, string& AccountNumber) {

	for (stClient& C : vClientRecord) {

		if (C.AccountNumber == AccountNumber) {

			C.MarkToDelete = true;
		}
	}

}

bool DeleteClient_Service(vector <stClient>& vClientRecord) {

	system("cls");

	ShowServiceScreen("Delete Client Screen");

	stClient Client;

	string AccountNumber = MyInput::ReadText("Enter Account Number");

	while (!FindClientByAccountNumber(vClientRecord, AccountNumber, Client)) {

		cout << "\n\nClient not found.\n\n";

		if (tolower(MyInput::ReadChar("Do you want to try again? (Y/N)")) == 'y') {

			AccountNumber = MyInput::ReadText("\nEnter account number");
		}
		else {
			return false;
		}
	}
	ShowClientRecord(Client);
	cout << endl;

	if (tolower(MyInput::ReadChar("Are you sure you want to delete this client? (Y/N)")) == 'y') {

		MarkClientToDeleteByAccountNumber(vClientRecord, AccountNumber);
		LoadClientsRecordToFile(vClientRecord, ClientsFileName);
		vClientRecord = LoadClientsRecordFromFile(ClientsFileName);

		cout << "\nClient (" << AccountNumber << ") deleted succesfully.\n\n\n";
	}

	BackMessage("main menu");
	return true;
}

void StartClientUpdateOperation(vector <stClient>& vClientRecord, string& AccountNumber) {

	for (stClient& C : vClientRecord) {

		if (C.AccountNumber == AccountNumber) {

			C = NewClientRecord(AccountNumber);
			break;
		}
	}

}

void DipositOperation(vector <stClient>& vClientRecord, string& accountNumber) {

	float DipositAmount = MyInput::ReadPositiveNumber("\nPlease Enter Diposit Amount?");

	if (tolower(MyInput::ReadChar("\n\nAre You Sure You Want To Perform This Transaction? (Y/N)")) == 'y') {

		for (stClient& C : vClientRecord) {

			if (C.AccountNumber == accountNumber) {

				C.AccountBalance += DipositAmount;
				cout << "\Diposit Operation Done Successfuly," << " New balance is: " << C.AccountBalance << endl << endl;
				break;
			}
		}
	}
	else {
		cout << "\nDeposit Operation Failed.\n\n";
	}
}
void Diposit_Service(vector <stClient>& vClientRecord) {

	system("cls");
	ShowServiceScreen("Diposit Screen");

	stClient Client;

	string AccountNumber = MyInput::ReadText("\nPlease enter account number");

	while (!FindClientByAccountNumber(vClientRecord, AccountNumber, Client)) {

		cout << "\nClient with (" << AccountNumber << ") dose not exit\n";
		AccountNumber = MyInput::ReadText("\nPlease Try Again");
	}
	ShowClientRecord(Client);

	DipositOperation(vClientRecord, AccountNumber);
	LoadClientsRecordToFile(vClientRecord, ClientsFileName);
	BackMessage("Transaction menu");
}

void WithdrawOperation(vector <stClient>& vClientRecord, string& accountNumber) {

	float WithdrawAmount = MyInput::ReadPositiveNumber("\nPlease Enter Withdraw Amount?");

	for (stClient& C : vClientRecord) {

		if (C.AccountNumber == accountNumber) {

			while (C.AccountBalance < WithdrawAmount) {

				cout << "Amount Exceeds the balance, you can draw up to " << C.AccountBalance << endl;
				WithdrawAmount = MyInput::ReadPositiveNumber("\nPlease Enter another Amount?");
			}

			if (tolower(MyInput::ReadChar("\n\nAre You Sure You Want To Perform This Transaction? (Y/N)")) == 'y') {
				C.AccountBalance -= WithdrawAmount;
				cout << "\Withdraw Operation Done Successfuly," << " New balance is: " << C.AccountBalance << endl << endl;
			}
			else {
				cout << "\nWithdraw Operation Failed.\n\n";
			}
		}
	}
}
void Withdraw_Service(vector <stClient>& vClientRecord) {

	system("cls");
	ShowServiceScreen("Withdraw Screen");

	stClient Client;

	string AccountNumber = MyInput::ReadText("\nPlease enter account number");

	while (!FindClientByAccountNumber(vClientRecord, AccountNumber, Client)) {

		cout << "\nClient with (" << AccountNumber << ") dose not exit\n";
		AccountNumber = MyInput::ReadText("\nPlease Try Again");
	}
	ShowClientRecord(Client);

	WithdrawOperation(vClientRecord, AccountNumber);
	LoadClientsRecordToFile(vClientRecord, ClientsFileName);
	BackMessage("Transaction menu");
}

void Transaction_Services(enTransactionsScreenComponents TransactionChoose , vector <stClient>& vClientRecord) {


	switch (TransactionChoose) {

	case enTransactionsScreenComponents::Diposit:

		Diposit_Service(vClientRecord);


		break;
	case enTransactionsScreenComponents::Withdraw:

		Withdraw_Service(vClientRecord);

		break;
	case enTransactionsScreenComponents::TotalBalances:

		ShowTotalBalances(vClientRecord);

		break;
	case enTransactionsScreenComponents::MainMenu:

		break;

	}

}

void GoToTransactionService(vector <stClient>& vClientRecord) {

	int TransactionChoose;

	do {
		system("cls");
		ShowTransactionsScreen();
		TransactionChoose = MyInput::ReadLimitedPositiveNumber("Choose what do you want to do", 1, 4);
		Transaction_Services((enTransactionsScreenComponents)TransactionChoose, vClientRecord);

	} while ((enTransactionsScreenComponents)TransactionChoose != enTransactionsScreenComponents::MainMenu);

	

}

bool UpdateClientInfo_Service(vector <stClient>& vClientRecord) {

	system("cls");

	ShowServiceScreen("Update Client Screen");

	stClient Client;

	string AccountNumber = MyInput::ReadText("\nEnter account number");


	while (!FindClientByAccountNumber(vClientRecord, AccountNumber, Client)) {

		cout << "\n\nClient not found.\n\n";

		if (tolower(MyInput::ReadChar("Do you want to try again? (Y/N)")) == 'y') {

			AccountNumber = MyInput::ReadText("\nEnter account number");
		}
		else {

			return false;
		}

	}

	cout << "\nUpdate Client With Account Number (" << AccountNumber << ")";

	ShowClientRecord(Client);



	if (tolower(MyInput::ReadChar("\n\nAre You Sure? (Y/N)")) == 'y') {

		StartClientUpdateOperation(vClientRecord, AccountNumber);
		LoadClientsRecordToFile(vClientRecord, ClientsFileName);

		cout << "Client updated sucessfully.\n\n";
	}

	BackMessage("main menu");

	return true;
}

bool FindClient_Service(vector <stClient>& vClientRecord) {

	system("cls");

	ShowServiceScreen("Find Client Screen");

	stClient Client;

	string AccountNumber = MyInput::ReadText("\nEnter account number");

	while (!FindClientByAccountNumber(vClientRecord, AccountNumber, Client)) {

		cout << "\n\nClient not found.\n\n";

		if (tolower(MyInput::ReadChar("Do you want to try again? (Y/N)")) == 'y') {

			AccountNumber = MyInput::ReadText("\nEnter account number");
		}
		else {
			return false;
		}
	}

	cout << "\nClient is found.";
	ShowClientRecord(Client);

	cout << endl;
	cout << endl;

	BackMessage("main menu");
	return true;
}

void Exit_Service() {

	system("cls");
	ShowServiceScreen("Program Ends :-)");
	system("pause > 0");
}

void BankServices(enMainScreenComponents& Choose, vector <stClient>& vClientRecord) {

	switch (Choose) {

	case enMainScreenComponents::ShowClientList:

		ShowClientsList(vClientRecord);
		break;

	case enMainScreenComponents::AddNewClient:

		AddNewClient_Service(vClientRecord);
		break;

	case enMainScreenComponents::DeleteClient:

		DeleteClient_Service(vClientRecord);
		break;
	case enMainScreenComponents::UpdateClientInfo:

		UpdateClientInfo_Service(vClientRecord);

		break;
	case enMainScreenComponents::FindClient:

		FindClient_Service(vClientRecord);

		break;
	case enMainScreenComponents::Transactions:

		GoToTransactionService(vClientRecord);

		break;
	case enMainScreenComponents::Exit:

		Exit_Service();

		break;
	}

}

void StartBankProgram() {

	enMainScreenComponents Choose;

	vector <stClient> vClientRecord = LoadClientsRecordFromFile(ClientsFileName);

	do {

		system("cls");

		ShowMainMenuScreen();

		Choose = (enMainScreenComponents)MyInput::ReadLimitedPositiveNumber("Choose what do you want to do?", 1, 7);

		BankServices(Choose, vClientRecord);

	} while (Choose != 7);


}

int main()
{

	StartBankProgram();

	return 0;
}
