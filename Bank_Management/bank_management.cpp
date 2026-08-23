#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <limits>
#include <unordered_map>
class Account
{
public:
    int accnumber;
    std::string holdername;
    std::string mobileno;
    std::string address;
    double balance;
    std::string pin;
};
class Transaction
{
public:
    int accnumber;
    std::string type;
    double amount;
    double balaftertransaction;
};
class Bank
{
private:
    std::unordered_map<int, Account> Accounts;
    std::vector<Transaction> Transactions;

public:
    void createaccount()
    {
        int id;
        std::string name;
        std::string phone;
        std::string addr;
        double bal;
        std::string pass;
        std::cout << "\n========== ADD NEW ACCOUNT ==========\n";
        std::cout << "Enter Account Number" << std::endl;
        std::cin >> id;
        if (duplicateaccount(id)) // helper function call
        {
            std::cout << "\n[Error] Account Already exists!\n"
                      << std::endl;
            return;
        }
        std::cout << "Enter Holder Name" << std::endl;
        std::cin.ignore();
        std::getline(std::cin, name);
          phone = getphone();
        std::cout << "Enter Address" << std::endl;
        std::getline(std::cin, addr);
        std::cout << "Enter Balance" << std::endl;
        std::cin >> bal;
        std::cin.ignore();
        std::cout << "-------------------" << std::endl;
        while (!isvalidamount(bal))
        {
            std::cout << "\n[Error] Enter Valid Value\n"
                      << std::endl;
            std::cout << "Try Again!" << std::endl;
            std::cin >> bal;
            std::cin.ignore();
        }
        std::cout << "Create PIN" << std::endl;
        std::getline(std::cin, pass);
        while (pass.length() != 4)
        {
            std::cout << "[Error]Enter only 4 Digit" << std::endl;
            std::cout << "Try Again..";
            std::getline(std::cin, pass);
        }

        Account acc; // class and create a object of class account and asign the values in class
        acc.accnumber = id;
        acc.holdername = name;
        acc.mobileno = phone;
        acc.address = addr;
        acc.balance = bal;
        acc.pin = pass;
        // store all data in map
        Accounts[id] = acc;

          savefile(); 
        std::cout << "\n[Success] Account Created\n"
                  << std::endl;
    }

    void depositmoney()
    {
        int id;
        double amount;
        std::cout << "\n========== DEPOSIT MONEY ==========\n";
        std::cout << "Enter Account Number" << std::endl;
        std::cin >> id;

        Account *acc = findaccount(id);
        if (!acc)
        {
            std::cout << "\n[Error] Account Not Found!\n"
                      << std::endl;
            return;
        }
        std::cout << "Enter Amount" << std::endl;
        std::cin >> amount;
        std::cout << "-------------------" << std::endl;
        while (!isvalidamount(amount))
        {
            std::cout << "\n[Error]Invalid Amount!\n"
                      << std::endl;
            std::cout << "Try Again: ";
            std::cin >> amount;
        }
        acc->balance += amount;
        // Transfer all data and info into vector
        recordtransaction(id, "Deposit", amount, acc->balance);
         savefile();
        std::cout << "\n[Success] Deposited!\n"
                  << std::endl;
    }

    void withdraw()
    {
        int id;
        double amt;
        std::cout << "\n========== WITHDRAW MONEY ==========\n";
        std::cout << "Enter Acccount Number" << std::endl;
        std::cin >> id;

        Account *acc = findaccount(id);
        if (!acc)
        {
            std::cout << "\n[Error] Account Not Found!\n"
                      << std::endl;
            return;
        }
        std::cout << "Enter Amount" << std::endl;
        std::cin >> amt;
        if (!isvalidamount(amt))
        {
            std::cout << "\n[Error]Invalid Amount!\n"
                      << std::endl;
            std::cout << "Try Again...";
            std::cin >> amt;
            return;
        }
        if (amt > acc->balance)
        {
            std::cout << "\n[Error]Insufficent Balance!\n"
                      << std::endl;
            std::cout << "Renter Amount" << std::endl;
            std::cin >> amt;
            return;
        }
        // Decrease the amount into the account
        acc->balance -= amt;
        recordtransaction(id, "Withdraw", amt, acc->balance);
        savefile();
        std::cout << "\n[Success] Withdraw Money!\n"
                  << std::endl;
        std::cout << "---------------------------" << std::endl;
    }

    void searchaccount()
    {
        int id;
        std::cout << "Enter Account Number" << std::endl;
        std::cin >> id;
        Account *acc = findaccount(id);
        if (!acc)
        {
            std::cout << "\n[Error] Account Not Found!\n"
                      << std::endl;
            return;
        }
        displayaccountdetails(*acc);
    }

    void checkbalance()
    {
        int id;
        std::cout << "Enter Account Number" << std::endl;
        std::cin >> id;
        Account *acc = findaccount(id);
        if (!acc)
        {
            std::cout << "\n[Error] Account Not Found!\n"
                      << std::endl;
            return;
        }
        // Show holder name and balance
        std::cout << "----------------------------------" << std::endl;
        std::cout << "Holder Name: " << acc->holdername << std::endl;
        std::cout << " Balance  :     " << acc->balance << std::endl;
        std::cout << "----------------------------------" << std::endl;
    }

    void displayaccount()
    {
        if (Accounts.empty())
        {
            std::cout << "\n[Error] NO Accounts!\n"
                      << std::endl;
            return;
        }
         
        for (auto it = Accounts.begin(); it != Accounts.end(); it++)
        {

           displayaccountdetails(it->second);
        }
    }

    void deleteaccount()
    {
        int id;
        std::cout << "Enter Account NUmber" << std::endl;
        std::cin >> id;

        Account *acc = findaccount(id);
        if (!acc)
        {
            std::cout << "\n[Error]Account Not existed!\n"
                      << std::endl;
            return;
        }
        Accounts.erase(id);
         savefile(); 
        std::cout << "\n[Success] Account Deleted!\n"
                  << std::endl;
    }
    void transfermoney()
    {
        int senderid;
        int receiverid;
        std::string pin;
        double amt;
        int max_attempt = 3;
        int attempt = 0;
 std::cout << "\n=========TRANSFER MONEY==========\n";
        std::cout << "Enter Account Number" << std::endl;
        std::cin >> senderid;

        Account *sender = findaccount(senderid);
        if (!sender)
        {
            std::cout << "\n[Error]Account Not Found!\n"
                      << std::endl;
            return;
        }
        std::cout << "Enter send Money" << std::endl;
        std::cin >> receiverid;

        Account *receiver = findaccount(receiverid);
        if (!receiver)
        {
            std::cout << "\n[Error] Receiver Account Not Found!\n"
                      << std::endl;
            return;
        }
        if (senderid == receiverid)
        {
            std::cout << "\n[Error]Invalid Transfer!\n"
                      << std::endl;
            return;
        }
        // create password(pin)and limits
        while (attempt < max_attempt)
        {
            std::cout << "Enter 4 Digit PIN" << std::endl;
            std::cin.ignore();
            std::getline(std::cin, pin);
            while (pin.length() != 4)
            {
                std::cout << "\n[Error]Invalid PIN, Enter 4 didgit!\n"
                          << std::endl;
                std::cout << "Try Again..";
                std::getline(std::cin, pin);
            }
            if (verifypin(*sender,pin))
            {
                break;
            }
            attempt++;
            if (attempt == max_attempt)
            {
                std::cout << "\n[Error] Transfer Cancelled!\n"
                          << std::endl;
                return;
            }
        }
        std::cout << "Enter Amount" << std::endl;
        std::cin >> amt;
        while (!isvalidamount(amt))
        {
            std::cout << "\n[Error]Invalid Amount!\n"
                      << std::endl;
            std::cout << "Try Again...";
            std::cin >> amt;
        }
        if (sender->balance < amt)
        {
            std::cout << "\n[Error]Insufficent Balance!\n"
                      << std::endl;
            return;
        }
        sender->balance -= amt;
        receiver->balance += amt;

        recordtransaction(senderid, "Transfer", amt, sender->balance);
        recordtransaction(receiverid, "Recevied", amt, receiver->balance);


         savefile(); 
        std::cout << "\n=========================================\n";
        std::cout << "          RECEIPT\n";
        std::cout << "=========================================\n";
        std::cout << "   From Account:          " << senderid << std::endl;
        std::cout << "   To Account  :          " << receiverid << std::endl;
        std::cout << "    Amount     :         " << amt << std::endl;
        std::cout << "Remaining Balance :         " << sender->balance << std::endl;
        std::cout << "=========================================\n";
    }

    void transferhistory()
    {
        int id;
        std::cout << "Enter Account Number" << std::endl;
        std::cin >> id;

        Account *acc = findaccount(id);
        if (!acc)
        {
            std::cout << "\n[Error]Acccount Not Found!\n"
                      << std::endl;
            return;
        }
        for (const auto &t : Transactions)
        {
            if (t.accnumber == id && t.type == "Transfer")
            {
                std::cout << "\n=========================================\n";
                std::cout << "          TRANSFER DETAILS\n";
                std::cout << "=========================================\n";
                std::cout << "Account Number:      " << t.accnumber << std::endl;
                std::cout << "     Type     :            " << t.type << std::endl;
                std::cout << "Transferd Amount:     " << t.amount << std::endl;
                std::cout << " Left Balance:     " << t.balaftertransaction << std::endl;
                std::cout << "=========================================\n";
            }
        }
    }

    void changepin()
    {
        int id;
        int attempts = 0;
        std::string oldpin;
        std::string newpin;
        std::string confirmpin;
        std::cout << "Enter Account Number" << std::endl;
        std::cin >> id;
        Account *acc = findaccount(id);
        if (!acc)
        {
            std::cout << "[Error] Account Not Found!" << std::endl;
            return;
        }
        while (attempts < 3)
        {
            if (verifypin(*acc,oldpin))
            {
                break;
            }
            attempts++;
            if (attempts == 3)
            {
                std::cout << "[Error] Too Many Attempts!" << std::endl;
                return;
            }
            std::cout << "[Error] Wrong pin, Try Again...";
            std::getline(std::cin, oldpin);
        }
        std::cout << "Enter New PIN" << std::endl;
        std::getline(std::cin, newpin);
        while (newpin.length() != 4)
        {
            std::cout << "\n[Error] Accept Only 4 Digit\n" << std::endl;
            std::getline(std::cin, newpin);
        }
        while (newpin == acc->pin)
        {
            std::cout << "Try Another PIN" << std::endl;
            std::getline(std::cin, newpin);
        }
        std::cout << "Confirm New PIN" << std::endl;
        std::getline(std::cin, confirmpin);
        while (confirmpin != newpin)
        {
            std::cout << "[Error] Enter same PIN" << std::endl;
            std::cout << "Enter New PIN Again" << std::endl;
            std::getline(std::cin, newpin);
            std::cout << "Confirm New PIN" << std::endl;
            std::getline(std::cin, confirmpin);
        }
        acc->pin = newpin;
         savefile(); 
        std::cout << "\n[Success] PIN Successfully Changed!\n" << std::endl;
    }

    // Helper functions

    bool duplicateaccount(const int &id)
    {
        auto it = Accounts.find(id);
        if (it == Accounts.end())
        {
            return false;
        }
        return true;
    }
    bool isvalidamount(double amount)
    {
        if (amount > 0)
        {
            return true;
        }
        return false;
    }

    bool verifypin(const Account &acc, const std::string pin)
    {
        if (acc.pin == pin)
        {
            return true;
        }
        return false;
    }

    void recordtransaction(int accnumber, std::string type,
                           double amount, double balaftertransaction)
    {
        Transaction t;
        t.accnumber = accnumber;
        t.type = type;
        t.amount = amount;
        t.balaftertransaction = balaftertransaction;
        Transactions.push_back(t);
    }

    void displayaccountdetails(Account &acc)
    {

        std::cout << "\n========== DISPLAY ACCOUNT ==========\n";
        std::cout << "Accounts Number:     " << acc.accnumber << std::endl;
        std::cout << " Holder Name   :     " << acc.holdername << std::endl;
        std::cout << "    Address    :     " << acc.address << std::endl;
        std::cout << "    Balance    :     " << acc.balance << std::endl;
        std::cout << "----------------------------------" << std::endl;
    }

    Account *findaccount(const int &id)
    {
        auto it = Accounts.find(id);
        if (it == Accounts.end())
        {
            return nullptr;
        }
        return &(it->second);
    }
    void savefile(){
        std::ofstream my_bank("Bank.txt");
        if(my_bank.fail()){
            std::cout<<"\n[Error]Bank File Not Found!\n"<<std::endl;
            return;
        }
        for(auto &pair: Accounts)
        {
            my_bank << pair.second.accnumber << ' '
                    << pair.second.holdername << ' '
                    << pair.second.mobileno << ' '
                    << pair.second.address << ' '
                    << pair.second.balance << ' '
                    << pair.second.pin << '\n';
        }
        my_bank.close();
        std::ofstream my_transaction("Transaction.txt");
        if(my_transaction.fail()){
            std::cout<<"\n[Error]Transaction File Not Found!\n"<<std::endl;
            return;
        }
        for(auto &t:Transactions){
            my_transaction << t.accnumber<<"\n";
            my_transaction << t.type <<"\n";
            my_transaction << t.amount<<"\n" ;
            my_transaction << t.balaftertransaction<<"\n" ;
        }
        my_transaction.close();
    }
    void loadfile(){
        std::ifstream my_bank("Bank.txt");
        if(my_bank.fail()){
            std::cout<<"\n[Error]Bank File Not Found\n"<<std::endl;
            return;
        }
        Account acc;
        while (my_bank>>acc.accnumber)
        {    my_bank>>acc.holdername;
             my_bank>>acc.mobileno;
             my_bank>>acc.address;
             my_bank>>acc.balance;
             my_bank>>acc.pin;
             Accounts[acc.accnumber] = acc;
            
        }
        my_bank.close();
        std::ifstream my_transaction("Transaction.txt");
        if(my_transaction.fail()){
            std::cout<<"\n[Error]Transaction File Not Found!\n"<<std::endl;
            return;
        }
        Transaction t;
        while (my_transaction>>t.accnumber)
        {
             my_transaction>>t.type;
             my_transaction>>t.amount;
             my_transaction>>t.balaftertransaction;
             Transactions.push_back(t);
        }
        my_transaction.close();}

        // Input validation

        std:: string getphone(){
            std::string phone;
            while (true) {
                bool alldigits = true;
                std::cout<<"Enter Mobile No."<<std::endl;
                std::getline(std::cin,phone);
                for(char ch : phone){
                    if(!std::isdigit(ch)){
                        alldigits = false;
                        break;
                    }
                }
                if(phone.length() == 10 && alldigits){
                    return phone;
                }
                std::cout<<"Invalid mobile number. Please enter exactly 10 digits."<<std::endl;
            }
        }
        void menu(){
             int choice;
        do
        {   std::cout << "\n=========================================\n";
            std::cout << "          BANK MANAGEMENT\n";
            std::cout << "=========================================\n";

            std::cout << "1.  Create Account\n";
            std::cout << "2.  Deposit\n";
            std::cout << "3.  Withdraw\n";
            std::cout << "4.  Search Account\n";      
            std::cout << "5.  Transfer\n";
            std::cout << "6.  Check Balance\n";
            std::cout << "7.  Change PIN\n";
            std::cout << "8.  Delete Account\n";
            std::cout << "9.  Display Account\n";
            std::cout << "10. Transaction History\n";
            std::cout << "11.     Exit\n";

            std::cout << "-----------------------------------------\n";
            std::cout << "Enter Choice : ";
            std::cin>> choice;

            switch (choice)
            {
            case 1:
                createaccount();
                break;
            case 2:
                depositmoney();
                break;
            case 3:
                withdraw();
                break;
            case 4:
            searchaccount();
                break;
            case 5:
                transfermoney();
                break;
            case 6:
                checkbalance();
                break;
            case 7:
                changepin();
                break;
            case 8:
                deleteaccount();
                break;
            case 9:
                displayaccount();
                break;
            case 10:
                transferhistory();
                break;
            case 11:
                savefile();
                  std::cout << "\n=========================================\n";
        std::cout << " Thank You For Using Bank Management\n";
        std::cout << "      Program Closed Successfully\n";
        std::cout << "=========================================\n";

                break;
            default:
                std::cout<<"Enter valid choice"<<std::endl;
                break;
            }
        } while (choice!=11);
        return ;

    }
    void adminlogin() {
        const int MAX_ATTEMPTS=3;
        int attempt = MAX_ATTEMPTS;
        while (attempt>0)
        {
            std:: string name;
            int pass;
            std::cout << "\n========== ADMIN LOGIN ==========\n";

            std::cout << "Username : ";
            std::getline(std::cin, name);

            std::cout << "Password : ";
            std::cin >> pass;
            std::cin.ignore();
            if(name=="Lucifer"&& pass==666) {
                std::cout << "\nLogin Successful!\n";
                menu();
                return;
            }
            attempt--;
            std::cout<<"Invalid username or password!"<<std::endl;
            if (attempt >0)
            {
                std::cout<<"Remaining Attempts:"<<attempt<<std::endl;
            }

        }
        std::cout<<"Maximum Attempts Reached!"<<std::endl;
        std::cout << "\n=========================================\n";
        std::cout << " Thank You For Using Bank Management\n";
        std::cout << "      Program Closed Successfully\n";
        std::cout << "=========================================\n";


        }       
    
};

    int main()
            {
                 std::cout << "=========================================\n";
                 std::cout << "      BANK MANAGEMENT SYSTEM\n";
                 std::cout << "=========================================\n";
                 Bank b;
                 b.loadfile();
                 b.adminlogin();
       
                return 0;
}

