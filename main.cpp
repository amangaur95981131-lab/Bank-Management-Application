#include <iostream>
#include <fstream>
#include <cstdio>
#include <cstring>
using namespace std;

class Bank
{
public:
    int accNo;
    char name[30];
    float balance;

    void create()
    {
        cout << "Enter Account Number: ";
        cin >> accNo;

        cout << "Enter Name: ";
        cin >> name;

        cout << "Enter Initial Balance: ";
        cin >> balance;
    }

    void show()
    {
        cout << "\n-------------------------";
        cout << "\nAccount No : " << accNo;
        cout << "\nName       : " << name;
        cout << "\nBalance    : " << balance;
        cout << "\n-------------------------\n";
    }
};

int main()
{
    Bank b;
    fstream file;
    int choice, acc;
    bool found;

    do
    {
        cout << "\n========== BANK MANAGEMENT ==========\n";
        cout << "1. Create Account\n";
        cout << "2. Display All Accounts\n";
        cout << "3. Search Account\n";
        cout << "4. Deposit\n";
        cout << "5. Withdraw\n";
        cout << "6. Balance Check\n";
        cout << "7. Update Account\n";
        cout << "8. Delete Account\n";
        cout << "9. Exit\n";

        cout << "Enter Choice: ";
        cin >> choice;

        switch(choice)
        {
        case 1:
            file.open("bank.dat", ios::binary | ios::app);

            b.create();

            file.write((char*)&b, sizeof(b));

            file.close();

            cout << "Account Created Successfully!\n";
            break;

        case 2:
            file.open("bank.dat", ios::binary | ios::in);

            while(file.read((char*)&b, sizeof(b)))
                b.show();

            file.close();
            break;

        case 3:
            cout << "Enter Account Number: ";
            cin >> acc;

            found = false;

            file.open("bank.dat", ios::binary | ios::in);

            while(file.read((char*)&b, sizeof(b)))
            {
                if(b.accNo == acc)
                {
                    b.show();
                    found = true;
                    break;
                }
            }

            if(!found)
                cout << "Account Not Found!\n";

            file.close();
            break;

        case 4:
            cout << "Enter Account Number: ";
            cin >> acc;

            found = false;

            file.open("bank.dat", ios::binary | ios::in | ios::out);

            while(file.read((char*)&b, sizeof(b)))
            {
                if(b.accNo == acc)
                {
                    float amt;

                    cout << "Enter Deposit Amount: ";
                    cin >> amt;

                    b.balance += amt;

                    file.seekp(file.tellg() - (streamoff)sizeof(b));

                    file.write((char*)&b, sizeof(b));

                    cout << "Deposit Successful!\n";

                    found = true;
                    break;
                }
            }

            if(!found)
                cout << "Account Not Found!\n";

            file.close();
            break;

        case 5:
            cout << "Enter Account Number: ";
            cin >> acc;

            found = false;

            file.open("bank.dat", ios::binary | ios::in | ios::out);

            while(file.read((char*)&b, sizeof(b)))
            {
                if(b.accNo == acc)
                {
                    float amt;

                    cout << "Enter Withdraw Amount: ";
                    cin >> amt;

                    if(amt <= b.balance)
                    {
                        b.balance -= amt;

                        file.seekp(file.tellg() - (streamoff)sizeof(b));

                        file.write((char*)&b, sizeof(b));

                        cout << "Withdrawal Successful!\n";
                    }
                    else
                    {
                        cout << "Insufficient Balance!\n";
                    }

                    found = true;
                    break;
                }
            }

            if(!found)
                cout << "Account Not Found!\n";

            file.close();
            break;

        case 6:
            cout << "Enter Account Number: ";
            cin >> acc;

            found = false;

            file.open("bank.dat", ios::binary | ios::in);

            while(file.read((char*)&b, sizeof(b)))
            {
                if(b.accNo == acc)
                {
                    cout << "\nCurrent Balance = " << b.balance << endl;
                    found = true;
                    break;
                }
            }

            if(!found)
                cout << "Account Not Found!\n";

            file.close();
            break;

        case 7:
            cout << "Enter Account Number: ";
            cin >> acc;

            found = false;

            file.open("bank.dat", ios::binary | ios::in | ios::out);

            while(file.read((char*)&b, sizeof(b)))
            {
                if(b.accNo == acc)
                {
                    cout << "Enter New Name: ";
                    cin >> b.name;

                    file.seekp(file.tellg() - (streamoff)sizeof(b));

                    file.write((char*)&b, sizeof(b));

                    cout << "Record Updated Successfully!\n";

                    found = true;
                    break;
                }
            }

            if(!found)
                cout << "Account Not Found!\n";

            file.close();
            break;

        case 8:
        {
            cout << "Enter Account Number: ";
            cin >> acc;

            ifstream fin("bank.dat", ios::binary);
            ofstream fout("temp.dat", ios::binary);

            found = false;

            while(fin.read((char*)&b, sizeof(b)))
            {
                if(b.accNo != acc)
                    fout.write((char*)&b, sizeof(b));
                else
                    found = true;
            }

            fin.close();
            fout.close();

            remove("bank.dat");
            rename("temp.dat", "bank.dat");

            if(found)
                cout << "Account Deleted Successfully!\n";
            else
                cout << "Account Not Found!\n";

            break;
        }

        case 9:
            cout << "Thank You!\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    } while(choice != 9);

    return 0;
}