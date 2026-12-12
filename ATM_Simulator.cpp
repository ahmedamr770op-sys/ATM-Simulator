#include <iostream>
#include <string>
#include <limits>
using namespace std;

int main()
{
    // Constants
    const double STARTING_BALANCE = 5000.0;
    const double MAX_AMOUNT = 10000.0;     // maximum for one deposit
    const double WITHDRAW_LIMIT = 3000.0;  // maximum for one withdrawal
    const double LOW_BALANCE = 500.0;
    const double SESSION_LIMIT = 5000.0;   // maximum total withdrawals
    const int MAX_ATTEMPTS = 3;            // PIN attempts

    // Variables
    double balance = STARTING_BALANCE;
    double amount = 0.0;
    double totalDeposited = 0.0;
    int choice = 0;
    int depositCount = 0;
    char confirm = 'n';
    bool validInput = false;
    string userName;
    double totalWithdrawn = 0.0;
    double allDeposits = 0.0;
    int pin = 1234;        // default PIN
    int enteredPin = 0;
    int newPin = 0;
    int attempts = 0;
    int withdrawChoice = 0;
    int transactions = 0;
    bool loggedIn = false;

    // Welcome message
    cout << "=====================================\n";
    cout << "    Welcome to the ATM Simulator\n";
    cout << "=====================================\n";
    cout << "Enter your name: ";
    getline(cin, userName);

    while (userName.empty())
    {
        cout << "Name cannot be empty. Try again: ";
        getline(cin, userName);
    }

    // PIN login with limited attempts
    while (!loggedIn && attempts < MAX_ATTEMPTS)
    {
        cout << "Enter your PIN: ";
        cin >> enteredPin;
        validInput = !cin.fail() && cin.peek() == '\n';
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (validInput && enteredPin == pin)
        {
            loggedIn = true;
            cout << "Login successful. Hello, " << userName << "!\n";
        }
        else
        {
            attempts++;
            cout << "Wrong PIN. Attempts left: " << MAX_ATTEMPTS - attempts << "\n";
        }
    }

    if (!loggedIn)
    {
        cout << "Status: Card blocked. Goodbye!\n";
        return 0;
    }

    // Keep the menu running until Exit is selected
    do
    {
        cout << "\n----------- Main Menu -----------\n";
        cout << "1. Check Balance\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Account Summary\n";
        cout << "5. Change PIN\n";
        cout << "6. Exit\n";
        cout << "Enter your choice (1-6): ";
        cin >> choice;

        // Reject letters and decimals in the menu
        if (cin.fail() || cin.peek() != '\n')
        {
            cin.clear();
            choice = 0;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice)
        {
        case 1:
            cout << "\nYour balance: " << balance << " EGP\n";
            if (balance < LOW_BALANCE)
                cout << "Status: Low balance\n";
            else
                cout << "Status: Balance is good\n";
            break;

        case 2:
            // Number of deposits (1 to 5)
            do
            {
                cout << "How many deposits do you want to make (1-5)? ";
                cin >> depositCount;
                validInput = !cin.fail() && cin.peek() == '\n'
                             && depositCount >= 1 && depositCount <= 5;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                if (!validInput)
                    cout << "Invalid number. Try again.\n";
            } while (!validInput);

            totalDeposited = 0.0;

            // for loop: process several deposits
            for (int i = 1; i <= depositCount; i++)
            {
                do
                {
                    cout << "Enter amount of deposit " << i << ": ";
                    cin >> amount;
                    validInput = !cin.fail() && cin.peek() == '\n'
                                 && amount > 0 && amount <= MAX_AMOUNT;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    if (!validInput)
                        cout << "Invalid amount. Enter more than 0 and up to "
                             << MAX_AMOUNT << ".\n";
                } while (!validInput);

                balance = balance + amount;               // calculation
                totalDeposited = totalDeposited + amount; // calculation
                allDeposits = allDeposits + amount;
                transactions++;
            }

            cout << "\nTotal deposited: " << totalDeposited << " EGP\n";
            cout << "New balance: " << balance << " EGP\n";
            cout << "Status: Deposit successful\n";
            break;

        case 3:
            // Fast cash menu
            do
            {
                cout << "\n1. 200 EGP\n";
                cout << "2. 500 EGP\n";
                cout << "3. 1000 EGP\n";
                cout << "4. Other amount\n";
                cout << "Enter your choice (1-4): ";
                cin >> withdrawChoice;
                validInput = !cin.fail() && cin.peek() == '\n'
                             && withdrawChoice >= 1 && withdrawChoice <= 4;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                if (!validInput)
                    cout << "Invalid choice. Try again.\n";
            } while (!validInput);

            if (withdrawChoice == 1)
                amount = 200;
            else if (withdrawChoice == 2)
                amount = 500;
            else if (withdrawChoice == 3)
                amount = 1000;
            else
            {
                do
                {
                    cout << "Enter amount to withdraw: ";
                    cin >> amount;
                    validInput = !cin.fail() && cin.peek() == '\n' && amount > 0;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    if (!validInput)
                        cout << "Invalid amount. Enter a positive number.\n";
                } while (!validInput);
            }

            // Nested if: check balance, then limit, then confirmation
            if (amount <= balance)
            {
                if (amount <= WITHDRAW_LIMIT && totalWithdrawn + amount <= SESSION_LIMIT)
                {
                    cout << "Confirm withdrawal? (y/n): ";
                    cin >> confirm;
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    if (confirm == 'y' || confirm == 'Y')
                    {
                        balance = balance - amount; // calculation
                        totalWithdrawn = totalWithdrawn + amount;
                        transactions++;
                        cout << "\nWithdrawn: " << amount << " EGP\n";
                        cout << "Remaining balance: " << balance << " EGP\n";
                        cout << "Status: Withdrawal successful\n";
                    }
                    else
                    {
                        cout << "Status: Withdrawal cancelled\n";
                    }
                }
                else
                {
                    cout << "Status: Rejected, the limit is "
                         << WITHDRAW_LIMIT << " EGP per withdrawal and "
                         << SESSION_LIMIT << " EGP per session\n";
                }
            }
            else
            {
                cout << "Status: Rejected, insufficient balance\n";
            }
            break;

        case 4:
            cout << "\n------- Account Summary -------\n";
            cout << "Name: " << userName << "\n";
            cout << "Total deposited: " << allDeposits << " EGP\n";
            cout << "Total withdrawn: " << totalWithdrawn << " EGP\n";
            cout << "Transactions: " << transactions << "\n";
            cout << "Current balance: " << balance << " EGP\n";
            if (transactions == 0)
                cout << "Status: No transactions yet\n";
            else
                cout << "Status: Account active\n";
            break;

        case 5:
            cout << "Enter your current PIN: ";
            cin >> enteredPin;
            validInput = !cin.fail() && cin.peek() == '\n';
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (validInput && enteredPin == pin)
            {
                do
                {
                    cout << "Enter new PIN (1000-9999): ";
                    cin >> newPin;
                    validInput = !cin.fail() && cin.peek() == '\n'
                                 && newPin >= 1000 && newPin <= 9999 && newPin != pin;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    if (!validInput)
                        cout << "Invalid PIN. Use 4 digits different from the old one.\n";
                } while (!validInput);

                pin = newPin;
                cout << "Status: PIN changed successfully\n";
            }
            else
            {
                cout << "Status: Wrong PIN, nothing changed\n";
            }
            break;

        case 6:
            cout << "\nFinal balance: " << balance << " EGP\n";
            cout << "Thank you, " << userName << ". Goodbye!\n";
            break;

        default:
            cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 6);

    return 0;
}
