//Giovanni Noriega
//COSC 1337
//product header
#ifndef PRODUCT_H
#define PRODUCT_H
#include <string>
using namespace std;


class Product
{
    private:
        std::string name;
        std::string category;
        int stock;
        int unitsPerCase;
        int reorderLevel;
        double cost;
        double price;
        int id;
    public:
    //default constructors
        Product();
        Product(std::string n, std::string cat, int s, int upc, int rl, double c, double p, int i);
    //GET FUNCTIONS
        int getId() const;
        int getCases() const;
        int getSingles() const;
        std::string getName() const;
        std::string getCategory() const;
        int getStock() const;
        int getUnitsPerCase() const;
        int getReorderLevel() const;
        double getCost() const;
        double getPrice() const;
    //SET FUNCTIONS
        void setId(int);
        void setUnitsPerCase(int upc);
        void setName(std::string n);
        void setCategory(std::string cat);
        void setStock(int s);
        void setReorderLevel(int rl);
        void setCost(double c);
        void setPrice(double p);
    //le print
        void print() const;

};

#endif 