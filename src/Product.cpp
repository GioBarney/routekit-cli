//Giovanni Noriega
//COSC 1337
//product main
#include "Product.h"
#include <iostream>
#include <iomanip>
//default constructors

Product::Product()
{
    name = "No info has been given";
    category = "N/A";
    id = 0; // Initialize ID to 0 for default constructor
    stock = 0;
    unitsPerCase = 1;
    reorderLevel = 0;
    cost = 0;
    price = 0;
}
// Parameterized constructor with input validation
Product::Product(std::string n, std::string cat, int s, int upc, int rl, double c, double p, int i)
{
    name = n;
    category = cat;
    id = i; // Initialize ID to the provided value
    if(s >= 0)
        {stock = s;}
    else
    { cout << "Stock Cannot Be less Than 0!" << endl;
        stock = 0;}
    if(upc > 0)
        {unitsPerCase = upc;}
    else
    { cout << "Units Per Case Cannot Be 0 Or Less!" << endl;
        unitsPerCase = 1;  }
    if (rl >= 0)
        {reorderLevel = rl;}
    else
    { cout << "Reorder Level Cannot Be less Than 0!" << endl;
        reorderLevel = 0;  }
    if(c > 0)
        {cost = c;}
    else
    { cout << "Cost Level Cannot Be 0 Or Less!" << endl;
        cost = 1;  }
    if(p > 0)
        {price = p;}
    else
    { cout << "Price Level Cannot Be 0 Or Less!" << endl;
        price = 1;  }

}
//GET FUNCTIONS
int Product::getId() const
{
    return id;
}
int Product::getCases() const
{
    return stock / unitsPerCase;
}
int Product::getSingles() const
{
    return stock % unitsPerCase;
}
std::string Product::getName() const
{
    return name;
}
std::string Product::getCategory() const
{
    return category;
}
int Product::getStock() const
{
    return stock;
}
int Product::getUnitsPerCase() const
{
    return unitsPerCase;
}
int Product::getReorderLevel() const
{
    return reorderLevel;
}
double Product::getCost() const
{
    return cost;
}
double Product::getPrice() const
{
    return price;
}
    //SET FUNCTIONS
void Product::setId(int i)
{
    id = i;
}
void Product::setUnitsPerCase(int upc)
{
    if (upc > 0)
    {
        unitsPerCase = upc;
    }
    
}
void Product::setName(std::string n)
{
    name = n;
}
void Product::setCategory(std::string cat)
{
    category = cat;
}
void Product::setStock(int s)
{
    if(s >= 0)
    {
        stock = s;
    }
}
void Product::setReorderLevel(int rl)
{
    if (rl >= 0)
    {
        reorderLevel = rl;
    }
}
void Product::setCost(double c)
{
    if (c > 0)
    {
        cost = c;
    }
}
void Product::setPrice(double p)
{
    if (p > 0)
    {
        price = p;
    }
}
    //le print
    /*setw() and left for column widths.
fixed and setprecision(2) for money later*/
void Product::print() const
{
    cout << "||          NAME          ||  ||  CATEGORY  ||  ||  STOCK  ||  ||  Units Per Case  ||  || ReOrder Level  ||  ||  COST  ||  ||  PRICE  ||  "  << endl;
    cout << "||  " << name << "  ||  " <<"||  " << category << "  ||  " << "||  " << stock << "  ||  " << "||  " << unitsPerCase << "  ||  " << "||  " << reorderLevel << "  ||  " << "||  " << cost << "  ||  " << "||  " << price << "  ||  " << endl;
}