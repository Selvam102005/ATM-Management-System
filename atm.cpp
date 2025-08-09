#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class atm {
    int no;
    int pin;
    string type;
    int amount;

public:
    void addAccount() {
        fstream file;
        file.open("atm.txt", ios::app);
        if (!file) {
            cout << "Error in opening the file" << endl;
            return;
        }

        cout << "\nEnter account number: ";
        cin >> no;
        cout << "Enter account type: ";
        cin.ignore();
        getline(cin, type);
        cout << "Enter pin: ";
        cin >> pin;
        cout << "Enter amount: ";
        cin >> amount;

        file << no << "\t" << pin << "\t" << type << "\t" << amount << "\n";
        file.close();

        cout << "Account added successfully.\n";
    }

    void withdraw() {
        int acc_no, acc_pin, acc_amount;
        string acc_type;
        int flag = 0;

        cout << "\nEnter your account number: ";
        cin >> acc_no;

        fstream file("atm.txt", ios::in);
        if (!file) {
            cout << "Error in opening the file" << endl;
            return;
        }
        fstream temp("temp.txt", ios::out);

        while (file >> no >> pin >> type >> amount) {
            if (no == acc_no) {
                flag = 1;
                acc_amount = amount;
                cout << "Enter account type: ";
                cin.ignore();
                getline(cin, acc_type);
                if (acc_type == type) {
                    cout << "Enter your pin: ";
                    cin >> acc_pin;
                    if (pin == acc_pin) {
                        int withdraw_amount;
                        cout << "Enter amount to withdraw: ";
                        cin >> withdraw_amount;

                        if (withdraw_amount <= amount) {
                            amount -= withdraw_amount;
                            cout << "Withdrawal successful. Your new balance: " << amount << endl;
                            receipt(no, type, acc_amount, withdraw_amount, 0);
                        } else {
                            cout << "Insufficient balance." << endl;
                        }
                    } else {
                        cout << "Wrong pin.\n";
                    }
                } else {
                    cout << "Wrong account type.\n";
                }
            }
            temp << no << "\t" << pin << "\t" << type << "\t" << amount << "\n";
        }

        if (flag == 0) cout << "Wrong account number.\n";

        file.close();
        temp.close();
        remove("atm.txt");
        rename("temp.txt", "atm.txt");
    }

    void deposit() {
        int acc_no, acc_pin, acc_amount;
        string acc_type;
        int flag = 0;

        cout << "\nEnter your account number: ";
        cin >> acc_no;

        fstream file("atm.txt", ios::in);
        if (!file) {
            cout << "Error in opening the file" << endl;
            return;
        }
        fstream temp("temp.txt", ios::out);

        while (file >> no >> pin >> type >> amount) {
            if (no == acc_no) {
                flag = 1;
                acc_amount = amount;
                cout << "Enter account type: ";
                cin.ignore();
                getline(cin, acc_type);
                if (acc_type == type) {
                    cout << "Enter your pin: ";
                    cin >> acc_pin;
                    if (pin == acc_pin) {
                        int deposit_amount;
                        cout << "Enter amount to deposit: ";
                        cin >> deposit_amount;
                        amount += deposit_amount;
                        cout << "Deposit successful. Your new balance: " << amount << endl;
                        receipt(no, type, acc_amount, deposit_amount, 1);
                    } else {
                        cout << "Wrong pin.\n";
                    }
                } else {
                    cout << "Wrong account type.\n";
                }
            }
            temp << no << "\t" << pin << "\t" << type << "\t" << amount << "\n";
        }

        if (flag == 0) cout << "Wrong account number.\n";

        file.close();
        temp.close();
        remove("atm.txt");
        rename("temp.txt", "atm.txt");
    }

    void resetpin() {
        int acc_no, oldpin, newpin;
        string acc_type;
        int flag = 0;

        cout << "\nEnter your account number: ";
        cin >> acc_no;

        fstream file("atm.txt", ios::in);
        if (!file) {
            cout << "Error in opening the file" << endl;
            return;
        }
        fstream temp("temp.txt", ios::out);

        while (file >> no >> pin >> type >> amount) {
            if (no == acc_no) {
                flag = 1;
                cout << "Enter account type: ";
                cin.ignore();
                getline(cin, acc_type);
                if (acc_type == type) {
                    cout << "Enter your old pin: ";
                    cin >> oldpin;
                    if (pin == oldpin) {
                        cout << "Enter new pin: ";
                        cin >> newpin;
                        pin = newpin;
                        cout << "Pin reset successfully.\n";
                    } else {
                        cout << "Wrong old pin.\n";
                    }
                } else {
                    cout << "Wrong account type.\n";
                }
            }
            temp << no << "\t" << pin << "\t" << type << "\t" << amount << "\n";
        }

        if (flag == 0) cout << "Wrong account number.\n";

        file.close();
        temp.close();
        remove("atm.txt");
        rename("temp.txt", "atm.txt");
    }

    void receipt(int acc_no, const string &type, int old_amount, int change_amount, int pro) {
        int n;
        cout << "Do you want receipt? (1 = Yes, 2 = No): ";
        cin >> n;
        if (n == 1) {
            cout << "\n----------------------------------------\n";
            cout << "               RECEIPT\n";
            cout << "----------------------------------------\n";
            cout << "Account number: " << acc_no << "\n";
            cout << "Account type: " << type << "\n";
            cout << "Old balance: " << old_amount << "\n";
            if (pro == 1) {
                cout << "Deposit amount: " << change_amount << "\n";
                cout << "New balance: " << old_amount + change_amount << "\n";
            } else {
                cout << "Withdraw amount: " << change_amount << "\n";
                cout << "New balance: " << old_amount - change_amount << "\n";
            }
            cout << "----------------------------------------\n";
            cout << "! Any problem contact your bank !\n";
            cout << "This is a computer-generated receipt; signature not needed\n";
        }
    }
};

int main() {
    atm a;
    int choice;
    do {
        cout << "\n------------------------\n";
        cout << "1. Add Account\n";
        cout << "2. Withdraw\n";
        cout << "3. Deposit\n";
        cout << "4. Reset PIN\n";
        cout << "5. Exit\n";
        cout << "------------------------\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: a.addAccount(); break;
            case 2: a.withdraw(); break;
            case 3: a.deposit(); break;
            case 4: a.resetpin(); break;
            case 5: cout << "Exiting...\n"; break;
            default: cout << "Invalid input.\n";
        }
    } while (choice != 5);

    return 0;
}
