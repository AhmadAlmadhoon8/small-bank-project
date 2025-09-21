#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;
const string ClientsFileName = "Clients.txt";
const string UsersFileName = "Users.txt";
void ShowMainMenue();
void ShowTransactionsMenue();
void ShowManageMenue();

struct sClient
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
	bool MarkForDelete = false;
};

struct sUser
{
	string UserName;
	string Password;
	short Permeation = 0;
};
sUser UserLogin;
vector<string> SplitString(string S1, string Delim)
{
	vector<string> vString;
	short pos = 0;
	string sWord; // define a string variable
	// use find() function to get the position of the delimiters
	while ((pos = S1.find(Delim)) != std::string::npos)
	{
		sWord = S1.substr(0, pos); // store the word
		if (sWord != "")
		{
			vString.push_back(sWord);
		}
		S1.erase(0, pos + Delim.length()); /* erase() until
		positon and move to next word. */
	}
	if (S1 != "")
	{
		vString.push_back(S1); // it adds last word of the string.
	}
	return vString;
}

sClient ConvertLinetoRecord(string Line, string Seperator = "#//#")
{
	sClient Client;
	vector<string> vClientData;
	vClientData = SplitString(Line, Seperator);
	Client.AccountNumber = vClientData[0];
	Client.PinCode = vClientData[1];
	Client.Name = vClientData[2];
	Client.Phone = vClientData[3];
	Client.AccountBalance = stod(vClientData[4]);//cast string to double
		return Client;
}

string ConvertRecordToLine(sClient Client, string Seperator ="#//#")
{
	string stClientRecord = "";
	stClientRecord += Client.AccountNumber + Seperator;
	stClientRecord += Client.PinCode + Seperator;
	stClientRecord += Client.Name + Seperator;
	stClientRecord += Client.Phone + Seperator;
	stClientRecord += to_string(Client.AccountBalance);
	return stClientRecord;
}

bool ClientExistsByAccountNumber(string AccountNumber, string FileName)
{
	vector <sClient> vClients;
	fstream MyFile;
	MyFile.open(FileName, ios::in);//read Mode
	if (MyFile.is_open())
	{
		string Line;
		sClient Client;
		while (getline(MyFile, Line))
		{
			Client = ConvertLinetoRecord(Line);
			if (Client.AccountNumber == AccountNumber)
			{
				MyFile.close();
				return true;
			}
			vClients.push_back(Client);
		}
		MyFile.close();
	}
	return false;
}

sClient ReadNewClient()
{
	sClient Client;
	cout << "Enter Account Number? ";
	// Usage of std::ws will extract allthe whitespace character
	getline(cin >> ws, Client.AccountNumber);
	while (ClientExistsByAccountNumber(Client.AccountNumber,
		ClientsFileName))
	{
		cout << "\nClient with [" << Client.AccountNumber 
			<< "]already exists, Enter another Account Number ? ";
			getline(cin >> ws, Client.AccountNumber);
	}
	cout << "Enter PinCode? ";
	getline(cin, Client.PinCode);
	cout << "Enter Name? ";
	getline(cin, Client.Name);
	cout << "Enter Phone? ";
	getline(cin, Client.Phone);
	cout << "Enter AccountBalance? ";
	cin >> Client.AccountBalance;
	return Client;
}

vector <sClient> LoadCleintsDataFromFile(string FileName)
{
	vector <sClient> vClients;
	fstream MyFile;
	MyFile.open(FileName, ios::in);//read Mode
	if (MyFile.is_open())
	{
		string Line;
		sClient Client;
		while (getline(MyFile, Line))
		{
			Client = ConvertLinetoRecord(Line);
			vClients.push_back(Client);
		}
		MyFile.close();
	}
	return vClients;
}

void PrintClientRecordLine(sClient Client)
{
	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(10) << left << Client.PinCode;
	cout << "| " << setw(40) << left << Client.Name;
	cout << "| " << setw(12) << left << Client.Phone;
	cout << "| " << setw(12) << left << Client.AccountBalance;
}

void PrintClientRecordBalanceLine(sClient Client)
{
	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(40) << left << Client.Name;
	cout << "| " << setw(12) << left << Client.AccountBalance;
}

void ShowAllClientsScreen()
{
	vector <sClient> vClients =
		LoadCleintsDataFromFile(ClientsFileName);
	cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ")Client(s).";
		cout <<"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "| " << left << setw(15) << "Accout Number";
	cout << "| " << left << setw(10) << "Pin Code";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Phone";
	cout << "| " << left << setw(12) << "Balance";
	cout <<
		"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	if (vClients.size() == 0)
		cout << "\t\t\t\tNo Clients Available In the System!";
	else
		for (sClient Client : vClients)
		{
			PrintClientRecordLine(Client);
			cout << endl;
		}
	cout <<
		"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
}

void ShowTotalBalances()
{
	vector <sClient> vClients =
		LoadCleintsDataFromFile(ClientsFileName);
	cout << "\n\t\t\t\t\tBalances List (" << vClients.size() << ")Client(s).";
		cout <<"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "| " << left << setw(15) << "Accout Number";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Balance";
	cout <<
		"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	double TotalBalances = 0;
	if (vClients.size() == 0)
		cout << "\t\t\t\tNo Clients Available In the System!";
	else
		for (sClient Client : vClients)
		{
			PrintClientRecordBalanceLine(Client);
			TotalBalances += Client.AccountBalance;
			cout << endl;
		}
	cout <<
		"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "\t\t\t\t\t Total Balances = " << TotalBalances;
}

void PrintClientCard(sClient Client)
{
	cout << "\nThe following are the client details:\n";
	cout << "-----------------------------------";
	cout << "\nAccout Number: " << Client.AccountNumber;
	cout << "\nPin Code : " << Client.PinCode;
	cout << "\nName : " << Client.Name;
	cout << "\nPhone : " << Client.Phone;
	cout << "\nAccount Balance: " << Client.AccountBalance;
	cout << "\n-----------------------------------\n";
}

bool FindClientByAccountNumber(string AccountNumber, vector <sClient> vClients, sClient& Client)
{
	for (sClient C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			Client = C;
			return true;
		}
	}
	return false;
}

sClient ChangeClientRecord(string AccountNumber)
{
	sClient Client;
	Client.AccountNumber = AccountNumber;
	cout << "\n\nEnter PinCode? ";
	getline(cin >> ws, Client.PinCode);
	cout << "Enter Name? ";
	getline(cin, Client.Name);
	cout << "Enter Phone? ";
	getline(cin, Client.Phone);
	cout << "Enter AccountBalance? ";
	cin >> Client.AccountBalance;
	return Client;
}

bool MarkClientForDeleteByAccountNumber(string AccountNumber,vector <sClient>& vClients)
{
	for (sClient& C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			C.MarkForDelete = true;
			return true;
		}
	}
	return false;
}

vector <sClient> SaveCleintsDataToFile(string FileName, vector<sClient> vClients)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out);//overwrite
	string DataLine;
	if (MyFile.is_open())
	{
		for (sClient C : vClients)
		{
			if (C.MarkForDelete == false)
			{
				//we only write records that are not marked for delete.
					DataLine = ConvertRecordToLine(C);
				MyFile << DataLine << endl;
			}
		}
		MyFile.close();
	}
	return vClients;
}

void AddDataLineToFile(string FileName, string stDataLine)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out | ios::app);
	if (MyFile.is_open())
	{
		MyFile << stDataLine << endl;
		MyFile.close();
	}
}

void AddNewClient()
{
	sClient Client;
	Client = ReadNewClient();
	AddDataLineToFile(ClientsFileName,
		ConvertRecordToLine(Client));
}

void AddNewClients()
{
	char AddMore = 'Y';
	do
	{
		//system("cls");
		cout << "Adding New Client:\n\n";
		AddNewClient();
		cout << "\nClient Added Successfully, do you want to add more clients ? Y / N ? ";
			cin >> AddMore;
	} while (toupper(AddMore) == 'Y');
}

bool DeleteClientByAccountNumber(string AccountNumber, vector<sClient>& vClients)
{
	sClient Client;
	char Answer = 'n';
	if (FindClientByAccountNumber(AccountNumber, vClients,Client))
	{
		PrintClientCard(Client);
		cout << "\n\nAre you sure you want delete this client? y/n? ";
			cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			MarkClientForDeleteByAccountNumber(AccountNumber,
				vClients);
			SaveCleintsDataToFile(ClientsFileName, vClients);
			//Refresh Clients
			vClients = LoadCleintsDataFromFile(ClientsFileName);
			cout << "\n\nClient Deleted Successfully.";
			return true;
		}
	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber
			<< ") is Not Found!";
		return false;
	}
}

bool UpdateClientByAccountNumber(string AccountNumber, vector<sClient>& vClients)
{
	sClient Client;
	char Answer = 'n';
	if (FindClientByAccountNumber(AccountNumber, vClients,
		Client))
	{
		PrintClientCard(Client);
		cout << "\n\nAre you sure you want update this client? y/n? ";
			cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			for (sClient& C : vClients)
			{
				if (C.AccountNumber == AccountNumber)
				{
					C = ChangeClientRecord(AccountNumber);
					break;
				}
			}
			SaveCleintsDataToFile(ClientsFileName, vClients);
			cout << "\n\nClient Updated Successfully.";
			return true;
		}
	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber
			<< ") is Not Found!";
		return false;
	}
}

bool DepositBalanceToClientByAccountNumber(string AccountNumber,double Amount, vector <sClient>& vClients)
{
	char Answer = 'n';
	cout << "\n\nAre you sure you want perfrom this transaction?y / n ? ";
		cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		for (sClient& C : vClients)
		{
			if (C.AccountNumber == AccountNumber)
			{
				C.AccountBalance += Amount;
				SaveCleintsDataToFile(ClientsFileName, vClients);
				cout << "\n\nDone Successfully. New balance is: " << C.AccountBalance;
				return true;
			}
		}
		return false;
	}
}

string ReadClientAccountNumber()
{
	string AccountNumber = "";
	cout << "\nPlease enter AccountNumber? ";
	cin >> AccountNumber;
	return AccountNumber;
}

void ShowDeleteClientScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tDelete Client Screen";
	cout << "\n-----------------------------------\n";
	vector <sClient> vClients =
	LoadCleintsDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();
	DeleteClientByAccountNumber(AccountNumber, vClients);
}

void ShowUpdateClientScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tUpdate Client Info Screen";
	cout << "\n-----------------------------------\n";
	vector <sClient> vClients =
		LoadCleintsDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();
	UpdateClientByAccountNumber(AccountNumber, vClients);
}

void ShowAddNewClientsScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tAdd New Clients Screen";
	cout << "\n-----------------------------------\n";
	AddNewClients();
}


void ShowFindClientScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tFind Client Screen";
	cout << "\n-----------------------------------\n";
	vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
	sClient Client;
	string AccountNumber = ReadClientAccountNumber();
	if (FindClientByAccountNumber(AccountNumber, vClients,Client))
		PrintClientCard(Client);
	else
		cout << "\nClient with Account Number[" << AccountNumber
		<< "] is not found!";
}

void ShowEndScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tProgram Ends :-)";
	cout << "\n-----------------------------------\n";
}

void ShowDepositScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tDeposit Screen";
	cout << "\n-----------------------------------\n";
	sClient Client;
	vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();
	while (!FindClientByAccountNumber(AccountNumber, vClients,Client))
	{
		cout << "\nClient with [" << AccountNumber << "] does not exist.\n";
			AccountNumber = ReadClientAccountNumber();
	}
	PrintClientCard(Client);
	double Amount = 0;
	cout << "\nPlease enter deposit amount? ";
	cin >> Amount;
	DepositBalanceToClientByAccountNumber(AccountNumber, Amount,vClients);
}

void ShowWithDrawScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tWithdraw Screen";
	cout << "\n-----------------------------------\n";
	sClient Client;
	vector <sClient> vClients =
		LoadCleintsDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();
	while (!FindClientByAccountNumber(AccountNumber, vClients,Client))
	{
		cout << "\nClient with [" << AccountNumber << "] does notexist.\n";
			AccountNumber = ReadClientAccountNumber();
	}
	PrintClientCard(Client);
	double Amount = 0;
	cout << "\nPlease enter withdraw amount? ";
	cin >> Amount;
	//Validate that the amount does not exceeds the balance
	while (Amount > Client.AccountBalance)
	{
		cout << "\nAmount Exceeds the balance, you can withdraw up to : " << Client.AccountBalance << endl;
			cout << "Please enter another amount? ";
		cin >> Amount;
	}
	DepositBalanceToClientByAccountNumber(AccountNumber, Amount * -1, vClients);
}

void ShowTotalBalancesScreen()
{
	ShowTotalBalances();
}

enum enTransactionsMenueOptions {
	eDeposit = 1, eWithdraw = 2,
	eShowTotalBalance = 3, eShowMainMenue = 4
};

enum enMainMenueOptions {
	eListClients = 1, eAddNewClient = 2,
	eDeleteClient = 3, eUpdateClient = 4, eFindClient = 5,
	eShowTransactionsMenue = 6, eMangeUsers = 7, eLogout = 8
};

void GoBackToMainMenue()
{
	cout << "\n\nPress any key to go back to Main Menue...";
	system("pause>0");
	ShowMainMenue();
}

void GoBackToTransactionsMenue()
{
	cout << "\n\nPress any key to go back to Transactions Menue...";
		system("pause>0");
	ShowTransactionsMenue();
}

short ReadTransactionsMenueOption()
{
	cout << "Choose what do you want to do? [1 to 4]? ";
	short Choice = 0;
	cin >> Choice;
	return Choice;
}

void PerfromTranactionsMenueOption(enTransactionsMenueOptions TransactionMenueOption)
{
	switch (TransactionMenueOption)
	{
	case enTransactionsMenueOptions::eDeposit:
	{
		system("cls");
		ShowDepositScreen();
		GoBackToTransactionsMenue();
		break;
	}
	case enTransactionsMenueOptions::eWithdraw:
	{
		system("cls");
		ShowWithDrawScreen();
		GoBackToTransactionsMenue();
		break;
	}
	case enTransactionsMenueOptions::eShowTotalBalance:
	{
		system("cls");
		ShowTotalBalancesScreen();
		GoBackToTransactionsMenue();
		break;
	}
	case enTransactionsMenueOptions::eShowMainMenue:
	{
		ShowMainMenue();
	}
	}
}

void ShowTransactionsMenue()
{
	system("cls");
	cout << "===========================================\n";
	cout << "\t\tTransactions Menue Screen\n";
	cout << "===========================================\n";
	cout << "\t[1] Deposit.\n";
	cout << "\t[2] Withdraw.\n";
	cout << "\t[3] Total Balances.\n";
	cout << "\t[4] Main Menue.\n";
	cout << "===========================================\n";
	PerfromTranactionsMenueOption((enTransactionsMenueOptions)ReadTransactionsMenueOption());
}

short ReadMainMenueOption()
{
	cout << "Choose what do you want to do? [1 to 8]? ";
	short Choice = 0;
	cin >> Choice;
	return Choice;
}

enum enPermeation
{
	eAllPermation = -1,
	eShowClientPermation = 1,
	eAddNewClientPermation = 2,
	eDeleteClientPermation = 4,
	eUpdateClientPermation = 8,
	eFindClientPermation = 16,
	eTransactionsPermation = 32,
	eMangeUserPermation = 64
};

sUser ConverLineToRecordUser(string Line, string Separater = "#//#")
{
	sUser User;
	vector<string> vUser = SplitString(Line, Separater);
	User.UserName = vUser[0];
	User.Password = vUser[1];
	User.Permeation = stoi(vUser[2]);
	return User;
}

bool IsUserFound(sUser& User, string FileName)
{
	sUser UsreFile;
	fstream MyFile;
	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{
		string Line = "";
		while (getline(MyFile, Line))
		{
			UsreFile = ConverLineToRecordUser(Line);
			if (UsreFile.UserName == User.UserName && UsreFile.Password == User.Password)
			{
				User = UsreFile;
				MyFile.close();
				return true;
			}
		}

	}
	return false;
	MyFile.close();

}

bool IsUsernameFound(sUser& User, string FileName)
{
	sUser UsreFile;
	fstream MyFile;
	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{
		string Line = "";
		while (getline(MyFile, Line))
		{
			UsreFile = ConverLineToRecordUser(Line);
			if (UsreFile.UserName == User.UserName)
			{
				MyFile.close();
				User = UsreFile;
				return true;
			}
		}

	}
	MyFile.close();
	return false;


}

sUser ReadUserName()
{
	sUser User;
	cout << "\nEnter Username? ";
	getline(cin >> ws, User.UserName);
	while (IsUsernameFound(User, UsersFileName))
	{
		cout << "User[" << User.UserName << "] Found.\n";
		cout << "\nEnter Username? ";
		getline(cin, User.UserName);
	}
	return User;
}

sUser VerifyUsername()
{
	sUser User;
	cout << "\nEnter Username? ";
	getline(cin >> ws, User.UserName);
	while (!IsUsernameFound(User, UsersFileName))
	{
		cout << "User[" << User.UserName << "] Not Found.\n";
		cout << "\nPlease enter Username? ";
		getline(cin, User.UserName);
	}
	return User;
}

void GrantingPermation(sUser& User)
{
	char YesOrNo;
	cout << "Do you want to give full access? y/n? ";
	cin >> YesOrNo;
	if (toupper(YesOrNo) == 'Y')
	{
		User.Permeation = enPermeation::eAllPermation;
	}
	else
	{
		cout << "\nDo you want to give access to:\n\n";
		cout << "Show Client List? y/n? ";
		cin >> YesOrNo;
		if (toupper(YesOrNo) == 'Y')
		{
			User.Permeation = enPermeation::eShowClientPermation;
		}

		cout << "\nAdd New Client? y/n? ";
		cin >> YesOrNo;
		if (toupper(YesOrNo) == 'Y')
		{
			User.Permeation += enPermeation::eAddNewClientPermation;
		}

		cout << "\nDelete Client? y/n? ";
		cin >> YesOrNo;
		if (toupper(YesOrNo) == 'Y')
		{
			User.Permeation += enPermeation::eDeleteClientPermation;
		}

		cout << "\nUpdate Client? y/n? ";
		cin >> YesOrNo;
		if (toupper(YesOrNo) == 'Y')
		{
			User.Permeation += enPermeation::eUpdateClientPermation;
		}

		cout << "\nFind Client? y/n? ";
		cin >> YesOrNo;
		if (toupper(YesOrNo) == 'Y')
		{
			User.Permeation += enPermeation::eFindClientPermation;
		}

		cout << "\nTransactions? y/n? ";
		cin >> YesOrNo;
		if (toupper(YesOrNo) == 'Y')
		{
			User.Permeation += enPermeation::eTransactionsPermation;
		}

		cout << "\nManage Users? y/n? ";
		cin >> YesOrNo;
		if (toupper(YesOrNo) == 'Y')
		{
			User.Permeation += enPermeation::eMangeUserPermation;
		}
	}
}

sUser ReadUser()
{
	sUser User = ReadUserName();
	cout << "Enter Password? ";
	getline(cin, User.Password);
	GrantingPermation(User);
	return User;

}

sUser ReadUsernameAndPassword()
{
	sUser User;
	cout << "Enter Username? ";
	getline(cin >> ws, User.UserName);
	cout << "Enter Passwrod? ";
	getline(cin, User.Password);
	return User;
}

void Login()
{
	cout << "\n_________________________________\n";
	cout << "\tLogin Screen\n";
	cout << "_________________________________\n";

	bool FoundUser;
	do
	{
		UserLogin = ReadUsernameAndPassword();
		FoundUser = IsUserFound(UserLogin, UsersFileName);
		if (FoundUser)
		{
			ShowMainMenue();
		}
		else
		{
			cout << "Invalid Username/Password!\n";
		}

	} while (!FoundUser);


}

short ReadChoose()
{
	short Choose;
	cout << "Choose what do you want to do? [1 to 6]? ";
	cin >> Choose;
	return Choose;
}

enum enManageOption
{
	eListUser = 1,
	eAddNewUser = 2,
	eDeleteUser = 3,
	eUpdateUser = 4,
	eFindUser = 5,
	eMainMeue = 6

};

void GoBackToManageMenue() 
{
	cout << "\n\nPress any ket to go back to Transactions meanu...";
	system("pause");
	ShowManageMenue();

}

vector <sUser> LoadUsersDataFromFile(string FileName)
{
	vector<sUser> Users;
	fstream MyFile;
	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{
		string Line = "";
		while (getline(MyFile, Line))
		{
			sUser User = ConverLineToRecordUser(Line);
			Users.push_back(User);
		}
	}
	MyFile.close();
	return Users;
}

void PrintUser(const sUser User)
{
	cout << "| " << setw(30) << left << User.UserName
		<< "| " << setw(15) << left << User.Password
		<< "| " << setw(20) << left << User.Permeation << endl;
}

void DisplayListUsers(vector<sUser> Users)
{
	cout << "\n\t\t\t\tUsers List(" << Users.size() << ") User(s).\n";
	cout << "_____________________________________________________________________________________________________\n\n";
	cout << "| " << setw(30) << left << "User Name"
		<< "| " << setw(15) << left << "Password"
		<< "| " << setw(20) << left << "Permissions";
	cout << "\n______________________________________________________________________________________________________\n\n";

	for (const sUser& User : Users)
	{
		PrintUser(User);
	}
	cout << "_____________________________________________________________________________________________________\n";
}

void ListUsers()
{
	vector<sUser> vUsers = LoadUsersDataFromFile(UsersFileName);
	DisplayListUsers(vUsers);
}

void DisplayScreen(string Message)
{
	cout << "\n__________________________________________\n";
	cout << "\t" << Message;
	cout << "\n__________________________________________\n";

}

string ConvertRecordToLineUser(const sUser& User, string separate = "#//#")
{
	string Line = User.UserName + separate;
	Line += User.Password + separate;
	Line += to_string(User.Permeation);
	return Line;
}

void SaveUserInFile(sUser User, string FileName)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out | ios::app);

	if (MyFile.is_open())
	{
		MyFile << ConvertRecordToLineUser(User) << endl;
	}
	MyFile.close();
}

void AddUser()
{
	cout << "Adding New User: \n\n";
	sUser User = ReadUser();
	SaveUserInFile(User, UsersFileName);
}

void AddUsers()
{
	char AddMoreUser;
	DisplayScreen("Add New User Screen");
	do
	{
		AddUser();
		cout << "User Added Successfully, do You want to add more Users? Y/N? ";
		cin >> AddMoreUser;
	} while (toupper(AddMoreUser) == 'Y');

}

void PrintUserCard(sUser User)
{
	cout << "\nThe Following are the User details:\n";
	cout << "_________________________________________\n";
	cout << "Username   : " << User.UserName << endl;
	cout << "Password   : " << User.Password << endl;
	cout << "Permeation : " << User.Permeation << endl;
	cout << "_________________________________________\n";
}

void DeleteUserFromFile(sUser User, string FileName)
{
	vector <sUser> Users = LoadUsersDataFromFile(FileName);
	fstream MyFile;
	MyFile.open(FileName, ios::out);

	if (MyFile.is_open())
	{
		for (sUser& UserFromFile : Users)
		{
			if (UserFromFile.UserName != User.UserName)
			{
				MyFile << ConvertRecordToLineUser(UserFromFile) << endl;
			}
		}
	}

	MyFile.close();
}


void DeleteUser()
{
	DisplayScreen("Delete Users Screen");
	sUser User = VerifyUsername();
	
	if (User.UserName == "Admin")
	{
		cout << "\nYou Cannot Delete This User.";
		return;
	}

	PrintUserCard(User);
	char SureDelete;
	cout << "Are you sure you want delete this User? y/n ?\n";
	cin >> SureDelete;
	if (toupper(SureDelete))
	{
		DeleteUserFromFile(User, UsersFileName);
		cout << "\n\nUser Deleted Successfully.";
	}
}

void SaveUsersInFile(const vector<sUser>& Users, const string& FileName)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out);

	if (MyFile.is_open())
	{
		for (const sUser& User : Users) 
		{
			MyFile << ConvertRecordToLineUser(User) << endl;
		}
	}
	MyFile.close();
	
}

void UpdateInfomationUser(sUser User)
{
	vector<sUser> Users = LoadUsersDataFromFile(UsersFileName);
	for(sUser& UserFromFile : Users)
	{ 
		if (UserFromFile.UserName == User.UserName)
		{
			cout << "Enter Password? ";
			getline(cin >> ws, UserFromFile.Password);
			GrantingPermation(UserFromFile);
			break;
		}
	}

	SaveUsersInFile(Users, UsersFileName);
}

void UpdateUser()
{
	DisplayScreen("Update Users Screen");
	sUser User = VerifyUsername();
	PrintUserCard(User);

	cout << "\n\nAre you sure you want Update this User? y/n ";
	char SureUpdate;
	cin >> SureUpdate;
	if (toupper(SureUpdate) == 'Y')
	{
		UpdateInfomationUser(User);
		cout << "\n\nUser Updated Sucessfully.\n";
	}
}

void FindUser()
{
	DisplayScreen("Find User Screen");
	sUser User = VerifyUsername();
	IsUserFound(User, UsersFileName);
	PrintUserCard(User);

}

void PerfromManageMenueOption(enManageOption Option)
{
	switch (Option)
	{
	case enManageOption::eListUser:
		system("cls");
		ListUsers();
		GoBackToManageMenue();
		break;
	case enManageOption::eAddNewUser:
		system("cls");
		AddUsers();
		GoBackToManageMenue();
		break;
	case enManageOption::eDeleteUser:
		system("cls");
		DeleteUser();
		GoBackToManageMenue();
		break;
	case enManageOption::eUpdateUser:
		system("cls");
		UpdateUser();
		GoBackToManageMenue();
		break;
	case enManageOption::eFindUser:
		system("cls");
		FindUser();
		GoBackToManageMenue();
		break;
	case enManageOption::eMainMeue:
		system("cls");
		ShowMainMenue();
		break;
	default:
		break;
	}
}

void ShowManageMenue()
{
	system("cls");
	cout << "================================================\n";
	cout << "\t\tManage Users Menue Screen\n";
	cout << "================================================\n";
	cout << "\t[1] List Users.\n";
	cout << "\t[2] Add New User.\n";
	cout << "\t[3] Delete User.\n";
	cout << "\t[4] Update User.\n";
	cout << "\t[5] Find User.\n";
	cout << "\t[6] Main Menue.\n";
	cout << "================================================\n";
	PerfromManageMenueOption((enManageOption)ReadChoose());
}

void UserNoHasPermation()
{
	DisplayScreen("Access Denied,\nYou dont Have Permission To Do this,\n\
Please Conact Your Admin");
}

bool CheckAccessPermission(enPermeation enPermation)
{
	return ((UserLogin.Permeation & enPermation) == enPermation || UserLogin.Permeation == enPermeation::eAllPermation);
}
void PerfromMainMenueOption(enMainMenueOptions MainMenueOption)
{
	switch (MainMenueOption)
	{
	case enMainMenueOptions::eListClients:
	{
		system("cls");
		if(CheckAccessPermission(enPermeation::eShowClientPermation))
		{ 
			ShowAllClientsScreen();
		}
		else
		{
			UserNoHasPermation();
		}
		GoBackToMainMenue();
		break;
	}

	case enMainMenueOptions::eAddNewClient:
	{
		system("cls");
		if (CheckAccessPermission(enPermeation::eAddNewClientPermation))
		{
			ShowAddNewClientsScreen();
		}
		else
		{
			UserNoHasPermation();
		}
		GoBackToMainMenue();
		break;
	}
	
	case enMainMenueOptions::eDeleteClient:
	{
		system("cls");
		if (CheckAccessPermission(enPermeation::eDeleteClientPermation))
		{
			ShowDeleteClientScreen();
		}
		else
		{
			UserNoHasPermation();
		}

		GoBackToMainMenue();
		break;
	}

	case enMainMenueOptions::eUpdateClient:
	{
		system("cls");
		if (CheckAccessPermission(enPermeation::eUpdateClientPermation))
		{
			ShowUpdateClientScreen();
		}
		else
		{
			UserNoHasPermation();
		}
		GoBackToMainMenue();
		break;
	}

	case enMainMenueOptions::eFindClient:
	{
		system("cls");
		if (CheckAccessPermission(enPermeation::eFindClientPermation))
		{
			ShowFindClientScreen();
		}
		else
		{
			UserNoHasPermation();
		}

		GoBackToMainMenue();
		break;
	}

	case enMainMenueOptions::eShowTransactionsMenue:
	{
		system("cls");
		if ((UserLogin.Permeation & enPermeation::eTransactionsPermation) == enPermeation::eTransactionsPermation || UserLogin.Permeation == -1)
		{
			ShowTransactionsMenue();
		}
		else
		{
			UserNoHasPermation();
		}
		GoBackToMainMenue();
		break;
	}

	case enMainMenueOptions::eMangeUsers:
	{
		system("cls");
		if (CheckAccessPermission(enPermeation::eTransactionsPermation))
		{
			ShowManageMenue();
		}
		else
		{
			UserNoHasPermation();
		}
		GoBackToMainMenue();
		break;
	}
	
	case enMainMenueOptions::eLogout:
		system("cls");
		Login();
		break;
	}
}

void ShowMainMenue()
{
	system("cls");
	cout << "===========================================\n";
	cout << "\t\tMain Menue Screen\n";
	cout << "===========================================\n";
	cout << "\t[1] Show Client List.\n";
	cout << "\t[2] Add New Client.\n";
	cout << "\t[3] Delete Client.\n";
	cout << "\t[4] Update Client Info.\n";
	cout << "\t[5] Find Client.\n";
	cout << "\t[6] Transactions.\n";
	cout << "\t[7] Mange Users.\n";
	cout << "\t[8] Logout.\n";
	cout << "===========================================\n";
	PerfromMainMenueOption((enMainMenueOptions)ReadMainMenueOption());
}


int main()
{
	Login();
	system("pause>0");
	return 0;
}