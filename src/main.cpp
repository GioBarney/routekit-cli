//Giovanni Noriega
//COSC 1337
//MAJOR PROJECT ROUTEKIT CLI

#include <iostream>
#include "Product.h"
#include "Inventory.h"
#include "Machine.h"
#include "PullSheet.h"


void menu();
void sleep(); // waits for user input so that the user gets a chance to read the output
int getChoice(int low, int high);
//function 1:
//ask for the snack size
//validate the snack size input
int snackAmount();
//function 2:
//create/update array with snack size input
//populate the array
void fillSnacks(Product* snacks, int size);
int main()
{
    
    // 1. Add 4–5 real products directly (pass 0 for the last arg so addProduct assigns the ID, and save each returned ID):
    Inventory inventory(5);
    int productIds[5];
    productIds[0] = inventory.addProduct(Product("Flaming Hot Mix 35pk", "Snacks", 10, 35, 5, 2.0, 3.0, 0));
    productIds[1] = inventory.addProduct(Product("Coke Can 35pk", "Beverages", 20, 35, 10, 1.5, 2.5, 0));
    productIds[2] = inventory.addProduct(Product("Fiesta Favorites Mix 35pk", "Snacks", 15, 35, 8, 1.0, 1.5, 0));
    productIds[3] = inventory.addProduct(Product("Chips Ahoy 24pk", "Snacks", 12, 24, 6, 2.5, 3.5, 0));
    productIds[4] = inventory.addProduct(Product("Ozarka Water 40pk", "Beverages", 25, 40, 15, 1.0, 2.0, 0));
    // 2. Add a SnackMachine and a DrinkMachine using std::make_unique + std::move:
    std::vector<std::unique_ptr<Machine>> machines;
    auto dhrSnack = std::make_unique<SnackMachine>(1, "Break Room");
    dhrSnack->addSlot("A1", productIds[0], 12, 4);   // needs 8
    dhrSnack->addSlot("A2", productIds[2], 12, 6);   
    dhrSnack->addSlot("A3", productIds[3], 12, 2);   
    dhrSnack->addSlot("A4", productIds[1], 12, 12);  
    // add 1-2 more slots
    machines.push_back(std::move(dhrSnack));

    auto dhrDrink = std::make_unique<DrinkMachine>(2, "Break Room");
    dhrDrink->addSlot("100", productIds[1], 6, 10);   // needs 10
    dhrDrink->addSlot("101", productIds[4], 6, 5);    // needs 15
    dhrDrink->addSlot("102", productIds[0], 6, 20);   // full
    dhrDrink->addSlot("103", productIds[2], 6, 0);    // needs 20
    machines.push_back(std::move(dhrDrink));

    //3. Print all 3 sections: Inventory: loop i from 0 to inventory.getCount() - 1 and call inventory.getAt(i).print();
    //Machines (polymorphism): for (const auto& m : machines) and cout m->getLocation(), m->typeName(), m->totalDeficit(), m->restockPriority().
    //Pull-Sheet: auto pull = generatePullSheet(inventory, machines);, then for (const auto& item : pull) and cout item.productName, item.totalNeeded, item.packable, item.cases, item.singles, item.shortage.
    for (int i = 0; i < inventory.getCount(); i++)
    {
        const Product& p = inventory.getAt(i);
        p.print();
    }
    //Change the drink slot capacities to 20 and add the machine and pull-sheet print loops. That's what proves your classes work.
    for (const auto& m : machines)
    {
        std::cout << "Machine ID: " << m->getId() << ", Location: " << m->getLocation() << ", Type: " << m->typeName()
                  << ", Total Deficit: " << m->totalDeficit() << ", Restock Priority: " << m->restockPriority() << std::endl;
    }
    auto pull = generatePullSheet(inventory, machines);

    for (const auto& item : pull)
    {
        std::cout << "Product: " << item.productName << ", Total Needed: " << item.totalNeeded << ", Packable: " << item.packable
                  << ", Cases: " << item.cases << ", Singles: " << item.singles << ", Shortage: " << item.shortage << std::endl;
    }
    /*
    while (true)
    {
        menu();
        int choice = getChoice(1, 4);
        switch (choice)
        {
        case 1:
                {
                    cout << "Current Inventory: " << endl;
                    inventory.printInventory();
                    sleep();
                    cout << "would you like to add a new product? (y/n): ";
                    char addChoice;
                    cin >> addChoice;
                    cin.ignore(1000, '\n'); // Clear the input buffer
                    cin.fail(); // Clear the fail state
                    if (addChoice == 'y' || addChoice == 'Y')
                    {
                        int snackSize = snackAmount();
                        Product* newSnacks = new Product[snackSize];
                        fillSnacks(newSnacks, snackSize);
                        for (int i = 0; i < snackSize; i++)
                        {
                            int newId = inventory.addProduct(newSnacks[i]);
                            if (newId != -1)
                            {
                                cout << "Added product with ID: " << newId << endl;
                            }
                            else
                            {
                                cout << "Failed to add product: ID already exists." << endl;
                            }
                        }
                        delete[] newSnacks; // Free the dynamically allocated array
                    }
                }
                break;
            case 2:
                {
                    // Implement functionality for choice 2
                }
                break;
            case 3:
                {
                    // Implement functionality for choice 3
                }
                break;
            case 4:
                std::cout << "Exiting program." << std::endl;
                return 0;
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
        }
    }
        */
    return 0;
}

void sleep()
{
    cout << "Press Enter to continue...";
    cin.ignore(1000, '\n');
    cin.get(); 
}

int getChoice(int low, int high)
{
    int choice;
    do
    {
        cout << "Please enter a number " << low << "-" << high << ": ";
        cin >> choice;
        if (cin.fail()) //cin fails if user enters anything other than a number
        {               //so we add this to clear cin
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "That's not a number!" << endl;
            choice = low - 1; //reset choice to low - 1 so the do while loop continues and theres never a number in choice that can break out of the loop conditions
        }
        else if (choice < low || choice > high)
        {
            cout << "Invalid input!" << endl;
        }
    }while(choice < low || choice > high);

    return choice;
}

void menu()
{
    cout << "======================" << endl;
    cout << "  RouteKit CLI Menu" << endl;
    cout << "======================" << endl;

    cout << "1. Inventory" << endl;
    cout << "2. Service-Log" << endl;
    cout << "3. Pull-Sheet" << endl;
    cout << "4. Quit" << endl;
}

//function 1:
//ask for the snack size
//validate the snack size input
int snackAmount()
{
    int snackSize;
    cout << "Enter The Amount of Snacks to insert!: ";
    do{
        cin >> snackSize;
        if (snackSize <= 0){cout << "\nSnack size cannot be less than or equal to 0!" << endl;}
        if (cin.fail()) //cin fails if user enters anything other than a number
        {               //so we add this to clear cin
            cin.clear();
            cin.ignore(1000, '\n');
        }

    }while(snackSize <= 0);
    cout << "SNACK SIZE: " << snackSize << endl;
    return snackSize;
}
//function 2:
//create/update array with snack size input
//populate the array
void fillSnacks(Product* snacks, int size)
{
    for(int i = 0; i < size; i++)
    {
        //Product(string n, string cat, int s, int upc, int rl, double c, double p)
        //name
        string name;
        cout << "Enter Snack Product Name: ";
        getline(cin >> ws, name);
        snacks[i].setName(name);
        //category
        string category;
        cout << "Enter The Category: ";
        getline(cin >> ws, category);
        snacks[i].setCategory(category);
        //stock
        int stock = 0;
        cout << "Enter The stock: ";
        cin >> stock;
        if (cin.fail()) //cin fails if user enters anything other than a number
        {               //so we add this to clear cin
            cin.clear();
            cin.ignore(1000, '\n');
        }
        snacks[i].setStock(stock);
        //Units Per Case
        int upc = 0;
        cout << "Enter The Units Per Case: ";
        cin >> upc;
        if (cin.fail()) //cin fails if user enters anything other than a number
        {               //so we add this to clear cin
            cin.clear();
            cin.ignore(1000, '\n');
        }
        snacks[i].setUnitsPerCase(upc);
        //restockLevel
        int rl = 0;
        cout << "Enter The Restock Level: ";
        cin >> rl;
        if (cin.fail()) //cin fails if user enters anything other than a number
        {               //so we add this to clear cin
            cin.clear();
            cin.ignore(1000, '\n');
        }
        snacks[i].setReorderLevel(rl);
        //cost
        double cost;
        cout << "Enter The Total Cost for the Product: ";
        cin >> cost;
        if (cin.fail()) //cin fails if user enters anything other than a number
        {               //so we add this to clear cin
            cin.clear();
            cin.ignore(1000, '\n');
        }
        snacks[i].setCost(cost);
        //price
        double price;
        cout << "Enter The Price for the Product (Ex: Small chips: $1.25): ";
        cin >> price;
        if (cin.fail()) //cin fails if user enters anything other than a number
        {               //so we add this to clear cin
            cin.clear();
            cin.ignore(1000, '\n');
        }
        snacks[i].setPrice(price);


    }
}
