#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include "MyStringLib.h"
/*
	 C:\Users\PC\Desktop\Programming-advicing\Libraries
*/

const string ClientsFile = "Clients_Lists.txt";
using namespace std;
//---------------Structures & Enums ------------------
enum enMenuOptions
{
	eShowClientList = 1,
	eAddNewClient = 2,
	eDeleteClient = 3,
	eUpdateClientInfo = 4,
	eFindClient = 5,
	eTransaction = 6,
	eExit = 7
};
enum enTransactionOptions
{
	eDeposit = 1,
	eWithDraw = 2,
	eTotalBalances = 3,
	eMainMenu = 4
};
struct sClient
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
};

//--------------------Functions-----------------------

string ConvertRecordToLine(sClient Client, string Seperator = "#//#")
{
	string stClientRecord = "";

	stClientRecord += MyStringLib::Trim2(Client.AccountNumber) + Seperator;
	stClientRecord += MyStringLib::Trim2(Client.PinCode) + Seperator;
	stClientRecord += MyStringLib::Trim2(Client.Name) + Seperator;
	stClientRecord += MyStringLib::Trim2(Client.Phone) + Seperator;
	stClientRecord += MyStringLib::Trim2(to_string(Client.AccountBalance));
	return stClientRecord;
}
sClient ConvertLineToRecord(string stClientRecord, string Seperator = "#//#")
{
	sClient Client;
	vector <string> vClientRecord;
	vClientRecord = MyStringLib::SplitString(stClientRecord, Seperator);
	Client.AccountNumber = vClientRecord[0];
	Client.PinCode = vClientRecord[1];
	Client.Name = vClientRecord[2];
	Client.Phone = vClientRecord[3];
	Client.AccountBalance = stod(vClientRecord[4]);//cast string to double

	return Client;
}
void SaveClientsToFile(vector <sClient>& Clients)
{
	fstream file;
	file.open(ClientsFile, ios::out);
	if (file.is_open())
	{
		for (sClient& Client : Clients)
		{
			file << ConvertRecordToLine(Client);
			file << endl;
		}		
	}
	else
	{
		cout << "\nThe FILE ERROR";
	}
	file.close();
}
void SaveClientToFile(string File, const string& Line)
{
	fstream file;
	file.open(File, ios::out | ios::app);
	if (file.is_open())
	{
		file << Line;
		file << endl;
		cout << "\nThe Client data is saved Succesfuly";
	}
	else
	{
		cout << "\nThe Client data does not be saved .";
	}
	file.close();
}
vector <sClient> LoadClientsDataFromFile(string FileName)
{
	fstream file;
	vector <sClient> Clients;
	string Line;
	file.open(FileName, ios::in);
	if (file.is_open())
	{
		while (getline(file, Line))
		{
			Clients.push_back(ConvertLineToRecord(Line));
		}
		file.close();
		return Clients;
	}
}

void PrintClientCard(sClient Client)
{
	cout << "\nThe following are Client Details :";
	cout << "\nAccount Number :" << Client.AccountNumber;
	cout << "\nPinCode        :" << Client.PinCode;
	cout << "\nName           :" << Client.Name;
	cout << "\nPhone          :" << Client.Phone;
	cout << "\nAccountBalance :" << Client.AccountBalance;
}
void PrintHeader(short ClientsNumber)
{
	cout << "\n\t\t\t\t\tClient List (" << ClientsNumber << ")Client(s).";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "| " << left << setw(15) << "Accout Number";
	cout << "| " << left << setw(10) << "Pin Code";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Phone";
	cout << "| " << left << setw(12) << "Balance";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
}
void ShowClient(sClient Client)
{
	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(10) << left << Client.PinCode;
	cout << "| " << setw(40) << left << Client.Name;
	cout << "| " << setw(12) << left << Client.Phone;
	cout << "| " << setw(12) << left << Client.AccountBalance;
	cout << endl;
}
void ShowGoBackMessage()
{
	cout << "\n\nPress any key to go back to Menu ...";
	system("pause>0");
}
short ReadUserChoice(string Message)
{
	short choice = 0;
	cout << Message;
	cin >> choice;
	return choice;
}

//------------------------Add New Client Operation--------------------
bool FindClientByAccountNumber(vector <sClient>& Clients, string AccountNumber);
sClient ReadNewClient(vector <sClient>& vClients)
{
	sClient Client;
	cout << "\nEnter Account Number? ";
	getline(cin >> ws, Client.AccountNumber);
	while (FindClientByAccountNumber(vClients,Client.AccountNumber ))
	{
		cout << "\nClient with [" << Client.AccountNumber << "] already exists, Enter another Account Number? ";
		getline(cin >> ws, Client.AccountNumber);
	}

	cout << "\nEnter PinCode? ";
	getline(cin, Client.PinCode);
	cout << "\nEnter Name? ";
	getline(cin, Client.Name);
	cout << "\nEnter Phone? ";
	getline(cin, Client.Phone);
	cout << "\nEnter AccountBalance? ";
	cin >> Client.AccountBalance;
	return Client;
}

void AddNewClientToFile(string FileName,vector <sClient>& vClients)
{
	cout << "\nAdding new client : \n";
	string Line = ConvertRecordToLine(ReadNewClient(vClients));
	SaveClientToFile(FileName, Line);
}
void PerformAddNewClientOption(string FileName,vector <sClient> & vClients)
{
	char C1 = 'Y';
	do
	{
		system("cls");
		AddNewClientToFile(FileName,vClients);
		cout << " .Do you Want to add more clients ?";
		cin >> C1;

	} while (toupper(C1) == 'Y');
	ShowGoBackMessage();

}

void PrintClients(vector <sClient>& Clients)
{

	for (sClient& Client : Clients)
	{
		ShowClient(Client);
	}
}
void PerformShowClientListOption(vector <sClient> vClients)
{
	PrintHeader(vClients.size());
	PrintClients(vClients);
	ShowGoBackMessage();
}

string ReadClientAccountNumber()
{
	string AccountNumber = "";
	cout << "\nPlease enter AccountNumber? ";
	cin >> AccountNumber;
	return AccountNumber;
}
bool FindClientByAccountNumber(vector <sClient>& Clients, string AccountNumber, sClient& Client, short& pos)
{
	for (short i = 0; i < Clients.size(); i++)
	{
		if (Clients[i].AccountNumber == AccountNumber)
		{
			Client = Clients[i];
			pos = i;
			return true;
		}
	}
	return false;
}
bool FindClientByAccountNumber(vector <sClient>& Clients, string AccountNumber)
{
	for (short i = 0; i < Clients.size(); i++)
	{
		if (Clients[i].AccountNumber == AccountNumber)
			return true;
	}
	return false;
}

void PerformFindClientByAccountNumberOption(vector <sClient>& Clients)
{
	short pos = 0;
	sClient Client;
	string AccountNumber = ReadClientAccountNumber();

	if (FindClientByAccountNumber(Clients, AccountNumber, Client, pos))
		PrintClientCard(Client);
	else
		cout << "\nThe Client is not found!!";
	
	ShowGoBackMessage();
}

bool ConfirmDeletOperation(sClient Client)
{
	char res = 'n';
	cout << "\nAre you sure to Delet this account ?\n ";
	PrintClientCard(Client);
	cout << "\n\nY/N : ";
	cin >> res;
	return toupper(res) == 'Y';
}
void DeletClientByAccountNumberOption(vector <sClient>& Clients)
{
	short pos = 0;
	sClient Client;
	string AccountNumber = ReadClientAccountNumber();
	if (FindClientByAccountNumber(Clients, AccountNumber, Client, pos))
	{
		if (ConfirmDeletOperation(Client))
		{
			Clients.erase(Clients.begin() + pos);
			SaveClientsToFile(Clients);
		}
		else
			cout << "\nThe Client is not been deleted";
	}
	else
		cout << "\nNo Client found";
	ShowGoBackMessage();

}

bool ConfirmUpdateOperation(sClient Client)
{
	char res = 'n';
	cout << "\nAre you sure to Update ? ";
	PrintClientCard(Client);
	cout << "\n\nY/N  : ";
	cin >> res;
	return toupper(res) == 'Y';
}
void UpdateInfo(vector <sClient>& vClients, short pos)
{
	cout << "\nEnter PinCode :";
	getline(cin >> ws, vClients[pos].PinCode);

	cout << "\nEnter Name :";
	getline(cin >> ws, vClients[pos].Name);

	cout << "\nEnter Phone :";
	getline(cin >> ws, vClients[pos].Phone);

	cout << "\nEnter Account Balance :";
	cin >> vClients[pos].AccountBalance;
}
void PerformUpdateClientByAccountNumberOption(vector <sClient>& Clients)
{
	short pos = 0;
	sClient Client;
	string AccountNumber = ReadClientAccountNumber();

	if (FindClientByAccountNumber(Clients, AccountNumber, Client, pos))
	{
		if (ConfirmUpdateOperation(Client))
		{
			UpdateInfo(Clients, pos);
			SaveClientsToFile(Clients);
		}
		else
			cout << "\nThe Client is not been Updated";
	}
	else
		cout << "\nNo Client found";
	ShowGoBackMessage();

}

void ShowDepositScreen()
{
	cout << "===========================================\n";
	cout << "           Deposit Screen\n";
	cout << "===========================================\n";
}
void DepositByAccountNumber(vector <sClient> & vClients,short pos,double Amount)
{
	vClients[pos].AccountBalance = vClients[pos].AccountBalance + Amount;
	cout << "\nDone with successfully . your New balance :" << vClients[pos].AccountBalance;
	SaveClientsToFile(vClients);
}
void DepositFromClientAccount(vector <sClient>& vClients)
{
	sClient Client;
	short pos;
	double DepositAmount;
	char isAgree = 'n';
	cout << "\nEnter Account Number? ";
	getline(cin >> ws, Client.AccountNumber);
	while (!FindClientByAccountNumber(vClients, Client.AccountNumber, Client, pos))
	{
		cout << "\nClient with [" << Client.AccountNumber << "] does not exists, Enter another Account Number? ";
		getline(cin >> ws, Client.AccountNumber);
	}
	PrintClientCard(Client);

	DepositAmount = (double)ReadUserChoice("\nPlease Enter deposit Amount :");
	cout << "\n\nAre you sure you want perform this transaction ? ";
	cin >> isAgree;

	if (toupper(isAgree) == 'Y')
	{
		DepositByAccountNumber(vClients, pos, DepositAmount);
	}
	else
	{
		cout << "\nNothing is happen .";
	}
	
}
void PerformDepositOption(vector <sClient>& vClients)
{
	ShowDepositScreen();
	DepositFromClientAccount(vClients);
	ShowGoBackMessage();
}

void ShowWithDrawScreen()
{
	cout << "===========================================\n";
	cout << "           WithDraw Screen\n";
	cout << "===========================================\n";
}
void DrawFromClientAccount(vector <sClient>& vClients)
{
	sClient Client;
	short pos;
	double DrawAmount;
	char isAgree = 'n';
	cout << "\nEnter Account Number? ";
	getline(cin >> ws, Client.AccountNumber);
	while (!FindClientByAccountNumber(vClients, Client.AccountNumber, Client, pos))
	{
		cout << "\nClient with [" << Client.AccountNumber << "] does not exists, Enter another Account Number? ";
		getline(cin >> ws, Client.AccountNumber);
	}
	PrintClientCard(Client);
	DrawAmount = (double)ReadUserChoice("\nPlease Enter WidthDraw Amount :");

	while (DrawAmount > Client.AccountBalance)
	{
		cout << "\nAmount Exceeds the balance .";
		DrawAmount = (double)ReadUserChoice("\nPlease Enter WidthDraw Amount :");
	}

	cout << "\n\nAre you sure you want perform this transaction ? ";
	cin >> isAgree;
	if (toupper(isAgree) == 'Y')
	{
		DepositByAccountNumber(vClients, pos, DrawAmount * (-1));
	}
	else
	{
		cout << "\nNothing is happen .";
	}
}
void PerformWithDrawOption(vector <sClient>& vClients)
{
	ShowWithDrawScreen();
	DrawFromClientAccount(vClients);
	ShowGoBackMessage();

}

void ShowClientBalance(sClient Client)
{
	cout << "| " << setw(20) << left << Client.AccountNumber;
	cout << "| " << setw(45) << left << Client.Name;
	cout << "| " << setw(17) << left << Client.AccountBalance;
	cout << endl;
}
void PrintClientsBalance(vector <sClient>& Clients)
{
	double Total = 0;
	for (sClient& Client : Clients)
	{
		Total = Total + Client.AccountBalance;
		ShowClientBalance(Client);
	}
	cout << "\n\n\n                  Total Balance :" << Total;
}
void PrintClientsBalances(vector <sClient>& vClients)
{
	cout << "\n\t\t\t\t\Balances List (" << vClients.size() << ")Client(s).";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "| " << left << setw(20) << "Accout Number";
	cout << "| " << left << setw(45) << "Client Name";
	cout << "| " << left << setw(17) << "Balance";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	PrintClientsBalance(vClients);

}
void PerformTotalBalancesOption(vector <sClient>& vClients)
{
	PrintClientsBalances(vClients);
	ShowGoBackMessage();
}

void DisplayMenu()
{
	cout << "===========================================\n";
	cout << "           Main Menu Screen\n";
	cout << "===========================================\n";
	cout << "[1] Show Client List.\n";
	cout << "[2] Add New Client.\n";
	cout << "[3] Delete Client.\n";
	cout << "[4] Update Client Info.\n";
	cout << "[5] Find Client.\n";
	cout << "[6] Transaction.\n";
	cout << "[7] Exit.\n";
	cout << "===========================================\n";
}
void DisplayTransactionMenu()
{
	cout << "===========================================\n";
	cout << "           Transaction Screen\n";
	cout << "===========================================\n";
	cout << "[1] Deposit.\n";
	cout << "[2] WithDraw.\n";
	cout << "[3] Total Balances.\n";
	cout << "[4] Main Menu.\n";
	cout << "===========================================\n";
}

void PerformTransactionOperations(enTransactionOptions Option, vector <sClient>& vClients)
{
	system("cls");

	switch (Option)
	{
	case enTransactionOptions::eDeposit:
		PerformDepositOption(vClients);
		break;
	case enTransactionOptions::eWithDraw:
		PerformWithDrawOption(vClients);
		break;
	case enTransactionOptions::eTotalBalances:
		PerformTotalBalancesOption(vClients);
		break;

	}
}
void PerformTransactionOption(vector <sClient>& vClients)
{
	enTransactionOptions UserChoice;
	do
	{
		system("cls");
		DisplayTransactionMenu();
		UserChoice = (enTransactionOptions) ReadUserChoice("\nChoose what do you want to do (1 to 4) : ");

		if (UserChoice != enTransactionOptions::eMainMenu)
			PerformTransactionOperations(UserChoice, vClients);
	} while (UserChoice != enTransactionOptions::eMainMenu);
}

void PerformBankOperations(enMenuOptions Option, string FileName)
{
	system("cls");
	vector <sClient> vClients = LoadClientsDataFromFile(ClientsFile);

	switch (Option)
	{
	case enMenuOptions::eShowClientList:
		PerformShowClientListOption(vClients);//Already Done
		break;
	case enMenuOptions::eAddNewClient:
		PerformAddNewClientOption(FileName, vClients);//Already Done
		break;
	case enMenuOptions::eDeleteClient:
		DeletClientByAccountNumberOption(vClients);//Already Done
		break;
	case enMenuOptions::eUpdateClientInfo:
		PerformUpdateClientByAccountNumberOption(vClients);//Already Done
		break;
	case enMenuOptions::eFindClient:
		PerformFindClientByAccountNumberOption(vClients);//Already Done
		break;
	case enMenuOptions::eTransaction:
		PerformTransactionOption(vClients);
	}
}
void StartBankSystem()
{
	enMenuOptions UserChoice;
	do
	{
		system("cls");
		DisplayMenu();
		UserChoice = (enMenuOptions) ReadUserChoice("\nChoose what do you want to do (1 to 7) : ");

		if (UserChoice != enMenuOptions::eExit)
			PerformBankOperations(UserChoice, ClientsFile);
	} while (UserChoice != enMenuOptions::eExit);
}

int main()
{
	StartBankSystem();
	return 0;
}