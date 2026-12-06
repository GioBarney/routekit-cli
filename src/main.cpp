//Giovanni Noriega
//COSC 1337
//MAJOR PROJECT ROUTEKIT CLI

#include <iostream>
#include "Product.h"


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
    int snackSize;
    int choice;
    cout << "Welcome to RouteKit CLI!\n" << endl;

    snackSize = snackAmount();

    Product* snackProduct = new Product[snackSize];
    fillSnacks(snackProduct, snackSize);
    for ( int i = 0 ; i < snackSize; i++)
    {
        snackProduct[i].print();
    }

    cout << "DELETING SNACK PRODUCT ARRAY";
    delete[] snackProduct;
    snackProduct = nullptr;

    /*
    Product Hershy("Hershy Milk Chocolate", "Candy", 156, 48, 12, 47.99, 2.25);
    cout << "UPC: "<< Hershy.getUnitsPerCase() << endl;
    cout << "ReOrder LEVEL: "<< Hershy.getReorderLevel() << endl;
    Hershy.setUnitsPerCase(-24);
    Hershy.setReorderLevel(-1);
    cout << "UPC: "<< Hershy.getUnitsPerCase() << endl;
    cout << "ReOrder LEVEL: "<< Hershy.getReorderLevel() << endl;
    cout << "Cases: " << Hershy.getCases() << endl;
    cout << "Singles: " << Hershy.getSingles() << endl;
    
    Hershy.setName("Hershy Milk Chocolate");
    Hershy.setCategory("Snack");
    Hershy.setStock(0);
    Hershy.setUnitsPerCase(0);
    Hershy.setReorderLevel(0);
    Hershy.setCost(0);
    Hershy.setPrice(0);
    Hershy.print();
    */
    /*
    do
    {

        menu();
        choice = getChoice(1, 4);
        switch(choice)
        {
            case 1:
                cout << "Inventory Coming Soon..." << endl;
                sleep();
                break;
            case 2:
                cout << "Service-Log Coming Soon..." << endl;
                sleep();
                break;
            case 3:
                cout << "Pull-Sheet Coming Soon..." << endl;
                sleep();
                break;
            case 4:
                cout << "Application Exit Commenced" << endl;
                
                break;
        }

    }while(choice != 4);

    cout << " G oO O D By e : )" << endl; 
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
