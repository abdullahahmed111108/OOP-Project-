#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;


class PasswordEntry
{
protected:
    char accountName[30];
    char username[30];
    char password[30];

public:
    void setData()
    {
        cout << "Account Name : ";
        cin >> accountName;

        cout << "Username : ";
        cin >> username;

        cout << "Password : ";
        cin >> password;
    }

    void display()
    {
        cout << "Account Name : " << accountName << endl;
        cout << "Username     : " << username << endl;
        cout << "Password     : " << password << endl;
    }

    friend class Vault;
};


class Security
{
public:

    void createMasterPassword()
    {
        char master[30];
        char confirm[30];

        cout << "Type Master Password : ";
        cin >> master;

        cout << "Confirm Password : ";
        cin >> confirm;

        if(strcmp(master, confirm) != 0)
        {
            cout << "+---------------------------------------+" << endl;
            cout << "|      PASSWORDS DON'T MATCH !!         |" << endl;
            cout << "+---------------------------------------+" << endl;

            createMasterPassword();
            return;
        }

        ofstream out("master.txt");
        out << master;
        out.close();

        cout << "+---------------------------------------+" << endl;
        cout << "|   MASTER PASSWORD CREATED SUCCESSFULLY|" << endl;
        cout << "+---------------------------------------+" << endl;
    }

    bool verifyMasterPassword()
    {
        char entered[30];
        char saved[30];

        cout << "Verify Password : ";
        cin >> entered;

        ifstream in("master.txt");
        in >> saved;
        in.close();

        if(strcmp(entered, saved) == 0)
        {
            cout << "+--------------------------+" << endl;
            cout << "|      ACCESS GRANTED      |" << endl;
            cout << "+--------------------------+" << endl;

            return true;
        }
        else{
            cout << "+--------------------------+" << endl;
            cout << "|      WRONG PASSWORD      |" << endl;
        cout << "+--------------------------+" << endl;

        return false;
    }
       
    }

    void changeMasterPassword()
    {
        char oldPass[30];
        char newPass[30];
        char confirm[30];
        char saved[30];

        cout << "Enter Old Password : ";
        cin >> oldPass;

        ifstream in("master.txt");
        in >> saved;
        in.close();

        if(strcmp(oldPass, saved) != 0)
        {
            cout << "+---------------------------------------+" << endl;
            cout << "|      INCORRECT OLD PASSWORD           |" << endl;
            cout << "+---------------------------------------+" << endl;
            return;
        }

        cout << "Enter New Password : ";
        cin >> newPass;

        cout << "Confirm New Password : ";
        cin >> confirm;

        if(strcmp(newPass, confirm) == 0)
        {
            ofstream out("master.txt");
            out << newPass;
            out.close();

            cout << "+---------------------------------------+" << endl;
            cout << "|   PASSWORD CHANGED SUCCESSFULLY       |" << endl;
            cout << "+---------------------------------------+" << endl;
        }
        else
        {
            cout << "+---------------------------------------+" << endl;
            cout << "|      PASSWORDS DON'T MATCH            |" << endl;
            cout << "+---------------------------------------+" << endl;
        }
    }
};


class Vault : public Security
{
public:

    void addPassword()
    {
        PasswordEntry p;

        p.setData();

        ofstream out("vault.txt", ios::app);

        out << p.accountName << " "
            << p.username << " "
            << p.password << endl;

        out.close();

        cout << "+----------------------------------+" << endl;
        cout << "|       PASSWORD STORED            |" << endl;
        cout << "+----------------------------------+" << endl;
    }

    void viewPasswords()
    {
        PasswordEntry p;

        ifstream in("vault.txt");

        if(!in)
        {
            cout << "+---------------------------------------+" << endl;
            cout << "|          NO PASSWORD FOUND            |" << endl;
            cout << "+---------------------------------------+" << endl;
            return;
        }

        int count = 1;

        cout << "+---------------------------------------+" << endl;
        cout << "|          STORED PASSWORDS             |" << endl;
        cout << "+---------------------------------------+" << endl;

        while(in >> p.accountName >> p.username >> p.password)
        {
            cout << "\nRecord # " << count++ << endl;
            p.display();
        }

        in.close();
    }

    void updatePassword()
    {
        PasswordEntry p;

        ifstream in("vault.txt");
        ofstream out("temp.txt");

        int num;
        int current = 1;

        viewPasswords();

        cout << "\nEnter Record Number To Update : ";
        cin >> num;

        while(in >> p.accountName >> p.username >> p.password)
        {
            if(current == num)
            {
                cout << "Enter New Password : ";
                cin >> p.password;
            }

            out << p.accountName << " "
                << p.username << " "
                << p.password << endl;

            current++;
        }

        in.close();
        out.close();

        remove("vault.txt");
        rename("temp.txt", "vault.txt");

        cout << "+---------------------------------------+" << endl;
        cout << "|   PASSWORD UPDATED SUCCESSFULLY       |" << endl;
        cout << "+---------------------------------------+" << endl;
    }

    void deletePassword()
    {
        PasswordEntry p;

        ifstream in("vault.txt");
        ofstream out("temp.txt");

        int num;
        int current = 1;

        viewPasswords();

        cout << "\nEnter Record Number To Delete : ";
        cin >> num;

        while(in >> p.accountName >> p.username >> p.password)
        {
            if(current != num)
            {
                out << p.accountName << " "
                    << p.username << " "
                    << p.password << endl;
            }

            current++;
        }

        in.close();
        out.close();

        remove("vault.txt");
        rename("temp.txt", "vault.txt");

        cout << "+---------------------------------------+" << endl;
        cout << "|   PASSWORD DELETED SUCCESSFULLY       |" << endl;
        cout << "+---------------------------------------+" << endl;
    }
};


class AdvancedVault : public Vault
{
public:

    void menu()
    {
        int choice;

        do
        {
            cout << "\n";
            cout << "+---------------------------------------+" << endl;
            cout << "|              MAIN MENU                |" << endl;
            cout << "+---------------------------------------+" << endl;
            cout << "| 1. Add New Password                   |" << endl;
            cout << "| 2. View All Passwords                 |" << endl;
            cout << "| 3. Update Password                    |" << endl;
            cout << "| 4. Delete Password                    |" << endl;
            cout << "| 5. Change Master Password             |" << endl;
            cout << "| 6. Exit                               |" << endl;
            cout << "+---------------------------------------+" << endl;

            cout << "Enter Choice : ";
            cin >> choice;

            switch(choice)
            {
                case 1:
                    addPassword();
                    break;

                case 2:
                    viewPasswords();
                    break;

                case 3:
                    updatePassword();
                    break;

                case 4:
                    deletePassword();
                    break;

                case 5:
                    changeMasterPassword();
                    break;

                case 6:
                    cout << "+----------------------------------+" << endl;
                    cout << "|          EXITING.....            |" << endl;
                    cout << "+----------------------------------+" << endl;
                    break;

                default:
                    cout << "+----------------------------------+" << endl;
                    cout << "|       INVALID CHOICE !!!         |" << endl;
                    cout << "+----------------------------------+" << endl;
            }

        }
        while(choice != 6);
    }
};


int main()
{
    AdvancedVault system;

    ifstream check("master.txt");

    cout << "\n";
    cout << "+----------------------------------+" << endl;
    cout << "|   SECURE PASSWORD VAULT SYSTEM   |" << endl;
    cout << "+----------------------------------+" << endl;

    if(!check)
    {
        system.createMasterPassword();
    }
    else
    {
        check.close();

        if(!system.verifyMasterPassword())
        {
            return 0;
        }
    }

    system.menu();

    return 0;
}