class Product{
    private:
    string productID;
    string productName;
    int price;

    Product(string productID,string productName,int price): productID(productID),productName(productName),price(price)
    public:

    string getName(){
        return this.productName;
    }

    string getId(){
        return this.productID;
    }
    int getPrice(){
        return this.price;
    }

};
struct InventoryItem{
    Product* product;
    int quantity;
}

class Inventory{
    private:
    unordered_map<string,*InventoryItem>inventory;


    public:

    void AddItemToInventory(Product* product,int quantity){
        inventory
    }
}