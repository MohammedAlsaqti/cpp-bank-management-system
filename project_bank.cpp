#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>

using namespace std;
const string ClientFileName = "Clint.txt";

void ShowMainMenue();
void ShowTransactionsMenue();

struct sClient {
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double Accountbalance = 0;
    bool MarkForDelete = false;

};

vector <string> SplitString(string S1, string Delim)
{
    vector<string> vString;
    short pos = 0;
    string sWord;

    while ((pos = S1.find(Delim)) != std::string::npos)
    {
        sWord = S1.substr(0, pos);
        if (sWord != "")
        {
            vString.push_back(sWord);

        }

        S1.erase(0, pos + Delim.length());
    }

    if (S1 != " ")
    {
        vString.push_back(S1);
    }

    return vString;
}

sClient ConvertLineToRecord(string line, string seperator = "#//#")
{
    sClient Client;
    vector<string>vStringData;
    vStringData = SplitString(line, seperator);

    Client.AccountNumber = vStringData[0];
    Client.PinCode = vStringData[1];
    Client.Name = vStringData[2];
    Client.Phone = vStringData[3];
    Client.Accountbalance = stod(vStringData[4]);

    return Client;
}

string ConvertRecordToLine(sClient Client, string Seperator = "#//#")
{
    string stClientRecord = "";

    stClientRecord += Client.AccountNumber + Seperator;
    stClientRecord += Client.PinCode + Seperator;
    stClientRecord += Client.Name + Seperator;
    stClientRecord += Client.Phone + Seperator;
    stClientRecord += to_string(Client.Accountbalance);

    return stClientRecord;
}

bool ClientExistsByAccountNumber(string AccountNumber, string FileName)
{
    vector<sClient> vClients;
    fstream MyFile;
    MyFile.open(FileName, ios::in);

    if (MyFile.is_open())
    {
        string Line;
        sClient Client;

        while (getline(MyFile,Line))
        {
            Client = ConvertLineToRecord(Line);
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

sClient ReadNewClint()
{
    sClient Client;
    cout << "Enter account Number?  ";

    //usage of stf::ws will extract allthe whitespace character
    getline(cin >> ws, Client.AccountNumber);

    while (ClientExistsByAccountNumber(Client.AccountNumber,ClientFileName))
    {
        cout << "\nClient with [" << Client.AccountNumber << "] already exists, Enter another Acount Number :";
        getline(cin >> ws, Client.AccountNumber);
    }
    
    cout << "Enter Pin Code?  ";
    getline(cin, Client.PinCode);

    cout << "Enter Name? ";
    getline(cin, Client.Name);

    cout << "Enter Phone?  ";
    getline(cin, Client.Phone);

    cout << "Enter account balance?  ";
    cin >> Client.Accountbalance;

    return Client;
}

vector<sClient> LoadClientDataFromFile(string FileName)
{
    vector<sClient> vClients;
    fstream MyFile;
    MyFile.open(FileName, ios::in);

    if (MyFile.is_open())
    {
        string line;
        sClient clint;

        while (getline(MyFile, line))
        {
            clint = ConvertLineToRecord(line);
            vClients.push_back(clint);
        }
        MyFile.close();
    }
    return vClients;
}

void PrintClientRecord(sClient Client)
{
    cout << "|" << setw(15) << left << Client.AccountNumber;
    cout << "|" << setw(10) << left << Client.PinCode;
    cout << "|" << setw(40) << left << Client.Name;
    cout << "|" << setw(12) << left << Client.Phone;
    cout << "|" << setw(12) << left << Client.Accountbalance;
}

void PrintClientRecordBalanceLine(sClient Client)
{
    cout << "|" << setw(15) << left << Client.AccountNumber;
    cout << "|" << setw(40) << left << Client.Name;
    cout << "|" << setw(12) << left << Client.Accountbalance;
}

void ShowAllClientsScreen()
{
    vector<sClient> vClients = LoadClientDataFromFile(ClientFileName);

    cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
    cout << "\n-------------------------------------------------------------";
    cout << "---------------------------------------\n" << endl;

    cout << "|" << left << setw(15) << "Account Number";
    cout << "|" << left << setw(10) << "Pin Code";
    cout << "|" << left << setw(40) << "Client Name";
    cout << "|" << left << setw(12) << "Phone ";
    cout << "|" << left << setw(12) << "Balance ";
    cout << "\n---------------------------------------------------------------";
    cout << "----------------------------------\n\n";

    if (vClients.size() == 0)
        cout << "\t\t\t\tNo Clients Available In the System!";
    else
    for (sClient Client : vClients)
    {
        PrintClientRecord(Client);
        cout << endl;
    }

    cout << "\n---------------------------------------------------------------";
    cout << "-----------------------------------\n\n";

}

void ShowTotalBalance()
{

    vector<sClient> vClients = LoadClientDataFromFile(ClientFileName);

    cout << "\n\t\t\t\t\tBalance List (" << vClients.size() << ") Client(s).";
    cout << "\n-------------------------------------------------------------";
    cout << "---------------------------------------\n" << endl;

    cout << "|" << left << setw(15) << "Account Number";
    cout << "|" << left << setw(40) << "Client Name";
    cout << "|" << left << setw(12) << "Balance ";
    cout << "\n---------------------------------------------------------------";
    cout << "----------------------------------\n\n";

    double TotalBalance = 0;

    if (vClients.size() == 0)
        cout << "\t\t\t\tNo Clients Available In the System!";
    else
        for (sClient Client : vClients)
        {
            PrintClientRecordBalanceLine(Client);
            TotalBalance += Client.Accountbalance;

            cout << endl;
        }

    cout << "\n---------------------------------------------------------------";
    cout << "-----------------------------------\n\n";
    cout << "\tTotalBalances =" << TotalBalance << endl;


}

void PrintClintCard(sClient Clint)
{
    cout << "The following are The clint Details :\n";
    cout << "--------------------------------------------------\n";
    cout << "Account Number :" << Clint.AccountNumber << endl;
    cout << "Pin Code :" << Clint.PinCode << endl;
    cout << "Name  :" << Clint.Name << endl;
    cout << "Phone  :" << Clint.Phone << endl;
    cout << "Account balance :" << Clint.Accountbalance << endl;
    cout << "--------------------------------------------------\n";
}

bool FindClientByAccountNumber(string AccountNumber, vector <sClient> vClients,sClient& Client)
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

sClient ChangClintRecord(string AccountNumber)
{
    sClient Client;

    Client.AccountNumber = AccountNumber;

    cout << "\n\nEnter Pin Code?  ";
    getline(cin >> ws, Client.PinCode);

    cout << "Enter Name? ";
    getline(cin, Client.Name);

    cout << "Enter Phone?  ";
    getline(cin, Client.Phone);

    cout << "Enter account balance?  ";
    cin >> Client.Accountbalance;
    return Client;
}

bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector<sClient>& vClients)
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

vector <sClient> SaveClientDataToFile(string ClientFileName, vector<sClient> vClients)
{
    fstream MyFile;
    MyFile.open(ClientFileName, ios::out);

    if (MyFile.is_open())
    {
        string DataLine;
        for (sClient C : vClients)
        {
            if (C.MarkForDelete == false)
            {
                DataLine = ConvertRecordToLine(C);
                MyFile << DataLine << endl;
            }
        }

        MyFile.close();
    }
    return vClients;
}

void AddDataLineToFile(string FileName, string stDataFile)
{
    fstream Myfile;
    Myfile.open(FileName, ios::out | ios::app);
    if (Myfile.is_open())
    {

        Myfile << stDataFile << endl;

        Myfile.close();

    }
}

void AddNewClient()
{
    sClient Client;
    Client = ReadNewClint();
    AddDataLineToFile(ClientFileName, ConvertRecordToLine(Client));
}

void AddNewClients() {
    char AddMore = 'Y';
    do
    {
        cout << "Adding New Client:\n\n";

        AddNewClient();
        cout << "\nClient Added Successfully, do you want to add more clients? Y/N? ";
        cin >> AddMore;

    } while (toupper(AddMore) == 'Y');

}

bool DeleteClientByAccountNumber(string AccountNumber, vector<sClient>& vClients)
{
    char Answer = 'n';
    sClient Client;
    if (FindClientByAccountNumber(AccountNumber, vClients, Client))
    {
        PrintClintCard(Client);
        cout << "\n\nAry you sure you want Delete this Client? y/n ?";
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {
            MarkClientForDeleteByAccountNumber(AccountNumber, vClients);
            SaveClientDataToFile(ClientFileName, vClients);

           //Refresh Clients
            vClients = LoadClientDataFromFile(ClientFileName);

            cout << "\n\nClient Deleted Successfully.";
            return true;

        }
    }
    else {

        cout << "Client With Account Number (" << AccountNumber << ") is not found!" << endl;
        return false;
    }
}

bool UpdataClientByAccountNumber(string AccountNumber, vector<sClient>& vClients)
{
    sClient Client;
    char Answer = 'n';
    if (FindClientByAccountNumber(AccountNumber, vClients, Client))
    {
        PrintClintCard(Client);
        cout << "Ary you sure you want Updata this Client? y/n ?";
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {
            for (sClient& C : vClients)
            {
                if (C.AccountNumber == AccountNumber)
                {
                    C = ChangClintRecord(AccountNumber);
                    break;
                }
            }

            SaveClientDataToFile(ClientFileName, vClients);


            cout << "\n\nClient Updata Successfully.";
            return true;

        }
    }
    else {

        cout << "Client With Account Number (" << AccountNumber << ") is not found!" << endl;
        return false;
    }
}

bool DepositBalanceTOClientByAccountNumber(string AccountNumber, double Amount, vector<sClient>& vClients)
{


    char Answer = 'n';

    cout << "Ary you sure you want perform this transaction? y/n ?";
    cin >> Answer;

    if (Answer == 'y' || Answer == 'Y')
    {
        for (sClient& C : vClients)
        {
            if (C.AccountNumber == AccountNumber)
            {
                C.Accountbalance += Amount;
                SaveClientDataToFile(ClientFileName, vClients);
                cout << "\n\Done  Successfully. New Balance is" << C.Accountbalance;

                return true;
            }

        }

        return false;
    }
}

string ReadClientAccountNumber()
{
	string AccountNumber = "";
	cout << "Please Enter AccountNumber ? ";
	cin >> AccountNumber;
	return AccountNumber;
}

void ShowDeleteClientScreen()
{
    cout << "\n------------------------------------------\n";
    cout << "\tDelete Client Screen";
    cout << "\n------------------------------------------\n";

    vector<sClient> vClients = LoadClientDataFromFile(ClientFileName);
    string AccountNumber = ReadClientAccountNumber();
    DeleteClientByAccountNumber(AccountNumber, vClients);
}

void ShowUpdateClientScreen()
{
    cout << "\n------------------------------------------\n";
    cout << "\tUpdate Client Info Screen";
    cout << "\n------------------------------------------\n";

    vector<sClient> vClients = LoadClientDataFromFile(ClientFileName);
    string AccountNumber = ReadClientAccountNumber();
    UpdataClientByAccountNumber(AccountNumber, vClients);
}

void ShowAddNewClientsScreen() 
{
    cout << "\n--------------------------------------------\n";
    cout << "\tAdd New Clients Screen";
    cout << "\n--------------------------------------------\n";

    AddNewClients();
} 

void ShowFindClientScreen()
{
    cout << "\n------------------------------------------\n";
    cout << "\Find Client Screen";
    cout << "\n------------------------------------------\n";

    vector<sClient> vClients = LoadClientDataFromFile(ClientFileName);
    string AccountNumber = ReadClientAccountNumber();
    sClient Client;
    if (FindClientByAccountNumber(AccountNumber, vClients, Client))
        PrintClintCard(Client);
    else
        cout << "\nClient with Account Number[" << AccountNumber << "] is not found!";
}

void ShowEndScreen()
{
    cout << "\n------------------------------------------\n";
    cout << "\tProgram Ends :-)";
    cout << "\n------------------------------------------\n";
}

void ShowDepositScreen()
{
    cout << "\n------------------------------------------\n";
    cout << "\Deposit Screen";
    cout << "\n------------------------------------------\n";

    sClient Client;

    vector<sClient> vClients = LoadClientDataFromFile(ClientFileName);
    string AccountNumber = ReadClientAccountNumber();
   

    while (!FindClientByAccountNumber(AccountNumber,vClients,Client))
    {
        cout << "\nClient with [" << AccountNumber << "] does not exist.\n";
        AccountNumber = ReadClientAccountNumber();
    }

    PrintClintCard(Client);

    double Amount = 0;
    cout << "\nPlease enter deposit amount?";
    cin >> Amount;

    DepositBalanceTOClientByAccountNumber(AccountNumber, Amount, vClients);

}

void ShowWithdrawScreen()
{
    cout << "\n------------------------------------------\n";
    cout << "\tWithdraw Screen";
    cout << "\n------------------------------------------\n";

    sClient Client;

    vector<sClient> vClients = LoadClientDataFromFile(ClientFileName);
    string AccountNumber = ReadClientAccountNumber();


    while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
    {
        cout << "\nClient with [" << AccountNumber << "] does not exist.\n";
        AccountNumber = ReadClientAccountNumber();
    }

    PrintClintCard(Client);

    double Amount = 0;
    cout << "\nPlease enter withdraw amount?";
    cin >> Amount;

    while (Amount > Client.Accountbalance)
    {
        cout << "\nAmount Exceeds the balance, you can Withdraw up to : " << Client.Accountbalance;
        cout << "\nPlease enter withdraw amount?";
        cin >> Amount;
    }

    DepositBalanceTOClientByAccountNumber(AccountNumber, Amount * -1, vClients);

}

void ShowTotalBalanceScreen()
{
    ShowTotalBalance();
}

enum enTransactionsMenueOptions
{
    eDiposit = 1, eWithdraw = 2,
    eShowTotalBalance = 3, eShowMainMenue = 4
};

enum enMainMenueOptions
{
    eListClients = 1, eAddNewClient = 2,
    eDeleteClient = 3, eUpdateClient = 4,
    FindClient = 5, eShowTransactionsMenue = 6, eExit = 7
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
short ReadTransactionMenueOption()
{
    short Choice = 0;
    cout << "Choose What Do you want to do? [1 to 4]? ";
    cin >> Choice;

    return Choice;
}

void PerformTransactionsMenueOption(enTransactionsMenueOptions TransactionMenueOption)
{
    switch (TransactionMenueOption)
    {
    case enTransactionsMenueOptions::eDiposit:
        system("cls");
        ShowDepositScreen();
        GoBackToTransactionsMenue();
        break;
    case enTransactionsMenueOptions::eWithdraw:
        system("cls");
        ShowWithdrawScreen();
        GoBackToTransactionsMenue();
        break;
    case enTransactionsMenueOptions::eShowTotalBalance:
        system("cls");
        ShowTotalBalanceScreen();
        GoBackToTransactionsMenue();
        break;
    case enTransactionsMenueOptions::eShowMainMenue:
        ShowMainMenue();

      
    }
}

void ShowTransactionsMenue()
{
    system("cls");
    cout << "================================================\n";
    cout << "\t\Transactions Menue Screen \n";
    cout << "================================================\n";
    cout << "\t [1] Deposit.\n";
    cout << "\t [2] Withdraw.\n";
    cout << "\t [3] Total Balances.\n";
    cout << "\t [4] Main Menue.\n";
    cout << "================================================\n";

    PerformTransactionsMenueOption((enTransactionsMenueOptions)ReadTransactionMenueOption());
}

short ReadMainMenueOption()
{
    short Choice = 0;
    cout << "Choose What Do you want to do? [1 to 6]? ";
    cin >> Choice;

    return Choice;
}

void PerformMainMenueOption(enMainMenueOptions MainMenueOption)
{
    switch (MainMenueOption)
    {
    case enMainMenueOptions::eListClients:
    {
        system("cls");
        ShowAllClientsScreen();
        GoBackToMainMenue();
        break;
    }
    case enMainMenueOptions::eAddNewClient:
        system("cls");
        ShowAddNewClientsScreen();
        GoBackToMainMenue();
        break;
    case enMainMenueOptions::eDeleteClient:
        system("cls");
        ShowDeleteClientScreen();
        GoBackToMainMenue();
        break;
    case enMainMenueOptions::eUpdateClient:
        system("cls");
        ShowUpdateClientScreen();
        GoBackToMainMenue();
        break;
    case enMainMenueOptions::FindClient:
        system("cls");
        ShowFindClientScreen();
        GoBackToMainMenue();
        break;
    case enMainMenueOptions::eShowTransactionsMenue:
        system("cls");
        ShowTransactionsMenue();
        GoBackToMainMenue();
        break;
    case enMainMenueOptions::eExit:
        system("cls");
        ShowEndScreen();
        break;
    }
}

void ShowMainMenue()
{
    system("cls");
    cout << "================================================\n";
    cout << "\t\tMain Menue Screen \n";
    cout << "================================================\n";
    cout << "\t [1] Show Client List.\n";
    cout << "\t [2] Add New Client.\n";
    cout << "\t [3] Delete Client.\n";
    cout << "\t [4] Update Client Info.\n";
    cout << "\t [5] Find Client.\n";
    cout << "\t [6] Transactions.\n";
    cout << "\t [7] Exit.\n";
    cout << "================================================\n";

    PerformMainMenueOption((enMainMenueOptions)ReadMainMenueOption());
}

int main()
{

    ShowMainMenue();
	system("pause>0");
	return 0;
}
