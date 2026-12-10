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
void inventoryMenu(Inventory& inventory);
void pullSheetMenu(const Inventory& inventory,
                   const std::vector<std::unique_ptr<Machine>>& machines);


int main()
{
    
    // 1. Add 5 real products to warehouse inventory (ID 0 = auto-assign)
    Inventory inventory(5);
    int productIds[5];
    productIds[0] = inventory.addProduct(Product("Flaming Hot Mix 35pk", "Snacks", 10, 35, 5, 2.0, 3.0, 0));
    productIds[1] = inventory.addProduct(Product("Coke Can 35pk", "Beverages", 20, 35, 10, 1.5, 2.5, 0));
    productIds[2] = inventory.addProduct(Product("Fiesta Favorites Mix 35pk", "Snacks", 10, 35, 8, 1.0, 1.5, 0));
    productIds[3] = inventory.addProduct(Product("Chips Ahoy 24pk", "Snacks", 12, 24, 6, 2.5, 3.5, 0));
    productIds[4] = inventory.addProduct(Product("Ozarka Water 40pk", "Beverages", 25, 40, 15, 1.0, 2.0, 0));

    // 2. Create SnackMachine and DrinkMachine in one polymorphic vector
    std::vector<std::unique_ptr<Machine>> machines;
    auto dhrSnack = std::make_unique<SnackMachine>(1, "Break Room");
    dhrSnack->addSlot("A1", productIds[0], 12, 4);   // needs 8
    dhrSnack->addSlot("A2", productIds[2], 12, 6);   
    dhrSnack->addSlot("A3", productIds[3], 12, 2);   
    dhrSnack->addSlot("A4", productIds[1], 12, 12);  
    machines.push_back(std::move(dhrSnack));

    auto dhrDrink = std::make_unique<DrinkMachine>(2, "Break Room");
    dhrDrink->addSlot("100", productIds[1], 6, 3);
    dhrDrink->addSlot("101", productIds[4], 6, 5);
    dhrDrink->addSlot("102", productIds[0], 6, 6);
    dhrDrink->addSlot("103", productIds[2], 6, 0);
    machines.push_back(std::move(dhrDrink));

    
    while (true)
    {
        menu();
        int choice = getChoice(1, 4);
        switch (choice)
        {
        case 1:
                {
                    inventoryMenu(inventory);

                }
                break;
            case 2:
                {
                    // Implement functionality for choice 2
                }
                break;
            case 3:
                {
                    pullSheetMenu(inventory, machines);
                }
                break;
            case 4:
                std::cout << "Exiting program." << std::endl;
                return 0;
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
        }
    }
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

void inventoryMenu(Inventory& inventory)
{
    while (true)
    {
        cout << "======================" << endl;
        cout << "  Inventory Menu" << endl;
        cout << "======================" << endl;

        cout << "1. View Inventory" << endl;
        cout << "2. Add Product" << endl;
        cout << "3. Change Product Details" << endl;
        cout << "4. Remove Product" << endl;
        cout << "5. Back to Main Menu" << endl;

        int choice = getChoice(1, 5);
        switch (choice)
        {
            case 1:
                {
                    cout << "Current Inventory: " << endl;
                    inventory.printInventory();
                    sleep();
                }
                break;
            case 2:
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
                break;
            case 3:
                {
                    // Implementation for changing product details
                    cout << "Enter the ID of the product you want to change: ";
                    int id;
                    cin >> id;
                    Product* prod = inventory.findById(id);
                    if (prod == nullptr)
                    {
                        cout << "Product not found." << endl;
                        sleep();
                    }
                    else
                    {
                        // Implementation for changing product details
                        cout << "Current details of product ID " << id << ":" << endl;
                        prod->print();
                        // Implementation for changing product details
                        while(true)
                        {
                            cout << "Select detail to change:" << endl;
                            cout << "1. Name" << endl;
                            cout << "2. Category" << endl;
                            cout << "3. Stock" << endl;
                            cout << "4. Units Per Case" << endl;
                            cout << "5. Reorder Level" << endl;
                            cout << "6. Cost" << endl;
                            cout << "7. Price" << endl;
                            cout << "8. Back to Inventory Menu" << endl;

                            int detailChoice = getChoice(1, 8);
                            if (detailChoice == 8)
                            {
                                break; // Exit the change details menu
                            }

                            switch (detailChoice)
                            {
                                case 1:
                                    {
                                        string newName;
                                        cout << "Enter new name: ";
                                        getline(cin >> ws, newName);
                                        prod->setName(newName);
                                    }
                                    break;
                                case 2:
                                    {
                                        string newCategory;
                                        cout << "Enter new category: ";
                                        getline(cin >> ws, newCategory);
                                        prod->setCategory(newCategory);
                                    }
                                    break;
                                case 3:
                                    {
                                        int newStock;
                                        cout << "Enter new stock: ";
                                        cin >> newStock;
                                        prod->setStock(newStock);
                                    }
                                    break;
                                case 4:
                                    {
                                        int newUnitsPerCase;
                                        cout << "Enter new units per case: ";
                                        cin >> newUnitsPerCase;
                                        prod->setUnitsPerCase(newUnitsPerCase);
                                    }
                                    break;
                                case 5:
                                    {
                                        int newReorderLevel;
                                        cout << "Enter new reorder level: ";
                                        cin >> newReorderLevel;
                                        prod->setReorderLevel(newReorderLevel);
                                    }
                                    break;
                                case 6:
                                    {
                                        double newCost;
                                        cout << "Enter new cost: ";
                                        cin >> newCost;
                                        prod->setCost(newCost);
                                    }
                                    break;
                                case 7:
                                    {
                                        double newPrice;
                                        cout << "Enter new price: ";
                                        cin >> newPrice;
                                        prod->setPrice(newPrice);
                                    }
                                    break;
                                default:
                                    cout << "Invalid choice." << endl;
                            }
                        }
                    }

                }
                break;
            case 4:
                {
                    // Implementation for removing product
                    while(true)
                    {
                        cout << "Enter the ID of the product you want to remove (or 0 to cancel): ";
                        int id;
                        cin >> id;
                        if(cin.fail()) //cin fails if user enters anything other than a number
                        {               //so we add this to clear cin
                            cin.clear();
                            cin.ignore(1000, '\n');
                            cout << "That's not a number!" << endl;
                            continue; // Prompt again
                        }
                        if (id == 0)
                        {
                            break; // Exit the remove product menu
                        }
                        if (inventory.removeProduct(id))
                        {
                            cout << "Product with ID " << id << " removed successfully." << endl;
                        }
                        else
                        {
                            cout << "Product with ID " << id << " not found." << endl;
                        }
                    }
                }
                break;
            case 5:
                return; // Exit the inventory menu and return to the main menu
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    }
}

void pullSheetMenu(const Inventory& inventory,
                   const std::vector<std::unique_ptr<Machine>>& machines)
{
    cout << "======================" << endl;
    cout << "  Pull Sheet Menu" << endl;
    cout << "======================" << endl;
    cout << "1. View Machines" << endl;
    cout << "2. Generate Pull Sheet" << endl;
    cout << "3. Back to Main Menu" << endl;

    int choice = getChoice(1, 3);
    switch (choice)
    {
        case 1:
            {
                for (const auto& m : machines)
                {
                    std::cout << "Machine ID: " << m->getId() << ", Location: " << m->getLocation() << ", Type: " << m->typeName()
                              << ", Total Deficit: " << m->totalDeficit() << ", Restock Priority: " << m->restockPriority() << std::endl;
                }
                sleep();
            }
            break;
        case 2:
            {
                cout << "Enter How many Machines you want to generate a pull sheet for (0 for all machines): ";
                int* machineArr = nullptr; // nothing allocated yet, so an early break can't leak
                int numMachines;
                int machineCount = 0;
                cin >> numMachines;
                if (cin.fail())
                {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid input. Please enter a valid number." << endl;
                    break;
                }
                if (numMachines < 0) // new int[-1] would crash the program
                {
                    cout << "Number of machines cannot be negative." << endl;
                    break;
                }
                machineArr = new int[numMachines];
                for (int i = 0; i < numMachines; ++i)
                {
                    cout << "Enter Machine ID " << (i + 1) << ": ";
                    int machineId;
                    cin >> machineId;
                    if (cin.fail())
                    {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "Invalid input. Please enter a valid number." << endl;
                        --i; // Decrement i to retry this iteration
                        continue;
                    }
                    if (machineId < 0)
                    {
                        cout << "Machine ID must be a positive number." << endl;
                        --i; // Decrement i to retry this iteration
                        continue;
                    }
                    // Check if the machine ID exists
                    bool found = false;
                    for (const auto& m : machines)
                    {
                        if (m->getId() == machineId)
                        {
                            machineCount++;
                            machineArr[i] = machineId;
                            found = true;
                            break;
                        }
                    }
                    if (!found)
                    {
                        cout << "Machine ID " << machineId << " not found. Please enter a valid ID." << endl;
                        --i; // Decrement i to retry this iteration
                    }
                }
                
                auto pull = generatePullSheet(inventory, machines, machineArr, machineCount);

                for (const auto& item : pull)
                {
                    std::cout << "Product: " << item.productName << ", Total Needed: " << item.totalNeeded << ", Packable: " << item.packable
                              << ", Cases: " << item.cases << ", Singles: " << item.singles << ", Shortage: " << item.shortage << std::endl;
                }
                sleep();
                delete[] machineArr; // Free the dynamically allocated array
                machineArr = nullptr; // Avoid dangling pointer
            }
            break;
        case 3:
            return; // Exit the pull sheet menu and return to the main menu
        default:
            std::cout << "Invalid choice. Please try again." << std::endl;
    }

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
