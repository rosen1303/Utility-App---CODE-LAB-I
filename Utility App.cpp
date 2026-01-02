#include <iostream>  // for inputs and output such as cin andcout
#include <vector>    // for storing the items in a list "vector"
#include <string>    // for using strings like choosing Drinks or Snaks "A2 or B1"
#include <iomanip>   // for formatting console output (setw, left, right)
#include <algorithm> // for functions like remove_if (cleaning input)

using namespace std;

// Helper: format money nicely and easy to understand
// We store money as pence (int) to avoid float rounding errors.
// Example: 150 pence = £1.50 which is simple to understand.
// -------------------------
string formatMoney(int pence)
{
    int pounds = pence / 100;
    int pennies = pence % 100;
    string result = "£" + to_string(pounds) + ".";
    if (pennies < 10)
        result += "0";
    result += to_string(pennies);
    return result;
}

// -------------------------
// Item class = one product in the machine either be Drink or a Snack
// -------------------------
class Item
{
public:
    string code;     // e.g. "A1"
    string name;     // e.g. "Coffee"
    string category; // e.g. "Hot Drinks"
    int pricePence;  // price in pence
    int stock;       // how many items are left eg "3-4-5"

    // Constructor: sets up an item when we create it
    Item(string c, string n, string cat, int price, int s)
    {
        code = c;
        name = n;
        category = cat;
        pricePence = price;
        stock = s;
    }
};

// -------------------------
// VendingMachine class = controls the whole program
// -------------------------
class VendingMachine
{
private:
    vector<Item> items; // list of products

    // ---------
    // Reads a line safely (removes spaces) so user input is cleaner and simpler
    // ---------
    string readLineClean(const string &prompt)
    {
        cout << prompt;
        string input;
        getline(cin, input);

        // remove spaces from input, so " A1 " becomes "A1"
        input.erase(remove_if(input.begin(), input.end(), ::isspace), input.end());

        // convert to uppercase so "a1" works the same as "A1" which is easier for the user and prevents errors
        for (char &ch : input)
            ch = toupper(ch);

        return input;
    }

    // ---------
    // Reads an integer safely (for money input)
    // Keeps asking until user types digits only
    // ---------
    int readIntSafe(const string &prompt)
    {
        while (true)
        {
            string input = readLineClean(prompt);

            if (input.empty())
            {
                cout << "Invalid input. Try again.\n";
                continue;
            }

            bool allDigits = true;
            for (char ch : input)
            {
                if (!isdigit(ch))
                {
                    allDigits = false;
                    break;
                }
            }

            if (!allDigits)
            {
                cout << "Please enter numbers only.\n";
                continue;
            }

            return stoi(input);
        }
    }

    // ---------
    // Finds an item by code (returns pointer or nullptr if not found)
    // ---------
    Item *findItemByCode(const string &code)
    {
        for (auto &item : items)
        {
            if (item.code == code)
                return &item;
        }
        return nullptr;
    }

    // ---------
    // Suggestion system (simple “intelligence” add-on)
    // ---------
    void suggestItem(const Item &bought)
    {
        if (bought.code == "A1")
        { // Coffee
            cout << "Suggestion: Coffee goes well with Biscuits (B2).\n";
        }
        else if (bought.code == "B3")
        { // Chocolate
            cout << "Suggestion: Chocolate goes well with Tea (A2).\n";
        }
    }

public:
    // Constructor: loads the default products into the vending machine
    VendingMachine()
    {
        items.push_back(Item("A1", "Coffee", "Hot Drinks", 150, 5));
        items.push_back(Item("A2", "Tea", "Hot Drinks", 130, 5));
        items.push_back(Item("A3", "Hot Chocolate", "Hot Drinks", 170, 3));

        items.push_back(Item("B1", "Crisps", "Snacks", 120, 4));
        items.push_back(Item("B2", "Biscuits", "Snacks", 100, 6));
        items.push_back(Item("B3", "Chocolate Bar", "Snacks", 110, 2));
    }

    // ---------
    // Displays items grouped by category (add-on feature)
    // ---------
    void displayMenu()
    {
        cout << "\n================= VENDING MACHINE =================\n";
        cout << "Money input is in pence (e.g. £1.50 = 150).\n";
        cout << "Type a code (A1, B2...) or X to exit.\n\n";

        // Show Hot Drinks
        cout << "---- HOT DRINKS ----\n";
        for (const auto &item : items)
        {
            if (item.category == "Hot Drinks")
            {
                cout << item.code << " - " << left << setw(15) << item.name
                     << " Price: " << setw(6) << formatMoney(item.pricePence)
                     << " Stock: " << item.stock << "\n";
            }
        }

        // Show Snacks
        cout << "\n---- SNACKS ----\n";
        for (const auto &item : items)
        {
            if (item.category == "Snacks")
            {
                cout << item.code << " - " << left << setw(15) << item.name
                     << " Price: " << setw(6) << formatMoney(item.pricePence)
                     << " Stock: " << item.stock << "\n";
            }
        }

        cout << "====================================================\n";
    }

    // ---------
    // Main program loop (user can buy multiple items)
    // ---------
    void run()
    {
        cout << "Welcome to the Ross Vending Machine!\n";

        while (true)
        {
            displayMenu();

            // Ask user to select a code
            string code = readLineClean("Enter selection: ");

            if (code == "X")
            {
                cout << "Goodbye!\n";
                break;
            }

            // Check if code exists
            Item *selected = findItemByCode(code);
            if (selected == nullptr)
            {
                cout << "Invalid code. Please try again.\n";
                continue;
            }

            // Check stock
            if (selected->stock <= 0)
            {
                cout << "Sorry, " << selected->name << " is OUT OF STOCK.\n";
                continue;
            }

            // Show what user picked
            cout << "You selected: " << selected->name
                 << " (" << formatMoney(selected->pricePence) << ")\n";

            // Money handling: keep asking until enough money is inserted
            int inserted = 0;
            while (inserted < selected->pricePence)
            {
                int remaining = selected->pricePence - inserted;

                // User inserts money as integer pence eg £1.50 = 150
                int add = readIntSafe("Insert pence (remaining " + to_string(remaining) + "p): ");

                inserted += add;

                if (inserted < selected->pricePence)
                {
                    cout << "Total inserted so far: " << inserted << "p\n";
                }
            }

            // Calculate change
            int change = inserted - selected->pricePence;

            // Dispense: reduce stock by 1
            selected->stock--;

            // Change returned in more money are given eg required 150p but user gives 170. Change =20p
            cout << "\n*** Dispensing: " << selected->name << " ***\n";
            cout << "Change returned: " << formatMoney(change) << " (" << change << "p)\n";

            // Sugestion for another item such as A1 and then B2 sugested for the user
            suggestItem(*selected);

            // Ask if they want another item (multiple purchase add-on)
            string again = readLineClean("\nBuy another item? (Y/N): ");
            if (again != "Y")
            {
                cout << "Thanks for using Ross Vending Machine!\n";
                break;
            }
        }
    }
};

int main()
{

    VendingMachine vm;
    vm.run();
    return 0;
}