
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

// Product Class
class Product {
private:
    int id;
    string name;
    double price;

public:
    Product() {
        id = 0;
        name = "";
        price = 0;
    }

    Product(int productId, string productName, double productPrice) {
        id = productId;
        name = productName;
        price = productPrice;
    }

    ~Product() {
    }

    int getId() {
        return id;
    }

    string getName() {
        return name;
    }

    double getPrice() {
        return price;
    }

    void display() {
        cout << left << setw(8) << id
             << setw(20) << name
             << fixed << setprecision(0)
             << price << " IQD" << endl;
    }
};


// Shopping Cart Class
class ShoppingCart {
private:
    vector<Product> products;
    vector<int> quantities;

public:
    ShoppingCart() {
        cout << "Shopping cart is ready." << endl;
    }

    ~ShoppingCart() {
    }

    // Function Overloading - Version 1
    void addProduct(int productId, int quantity,
                    vector<Product> store) {

        for (int i = 0; i < store.size(); i++) {

            if (store[i].getId() == productId) {
                addProduct(store[i], quantity);
                return;
            }
        }

        cout << "Product ID not found." << endl;
    }

    // Function Overloading - Version 2
    void addProduct(Product product, int quantity) {

        if (quantity <= 0) {
            cout << "Quantity must be greater than zero." << endl;
            return;
        }

        for (int i = 0; i < products.size(); i++) {

            if (products[i].getId() == product.getId()) {
                quantities[i] = quantities[i] + quantity;

                cout << "Product quantity updated." << endl;
                return;
            }
        }

        products.push_back(product);
        quantities.push_back(quantity);

        cout << "Product added to cart." << endl;
    }

    void removeProduct(int productId) {

        for (int i = 0; i < products.size(); i++) {

            if (products[i].getId() == productId) {

                products.erase(products.begin() + i);
                quantities.erase(quantities.begin() + i);

                cout << "Product removed from cart." << endl;
                return;
            }
        }

        cout << "This product is not in your cart." << endl;
    }

    double calculateSubtotal() {

        double total = 0;

        for (int i = 0; i < products.size(); i++) {
            total = total +
                    products[i].getPrice() * quantities[i];
        }

        return total;
    }

    bool isEmpty() {
        return products.empty();
    }

    void displayCart() {

        if (isEmpty()) {
            cout << "Your cart is empty." << endl;
            return;
        }

        cout << "\n---------- YOUR CART ----------" << endl;

        for (int i = 0; i < products.size(); i++) {

            cout << products[i].getName()
                 << " | Quantity: " << quantities[i]
                 << " | Price: " << fixed << setprecision(0)
                 << products[i].getPrice() * quantities[i]
                 << " IQD" << endl;
        }

        cout << "Subtotal: "
             << fixed << setprecision(0)
             << calculateSubtotal() << " IQD" << endl;
    }
};


// Base Delivery Class
class Delivery {
protected:
    string customerLocation;

public:
    Delivery(string location) {
        customerLocation = location;
    }

    virtual double getDeliveryCost() {
        return 0;
    }

    virtual void showDeliveryInfo() {
        cout << "Delivery location: "
             << customerLocation << endl;
    }

    virtual ~Delivery() {
    }
};


// Inheritance
class StandardDelivery : public Delivery {

public:
    StandardDelivery(string location) : Delivery(location) {
    }

    double getDeliveryCost() {
        return 3000;
    }

    void showDeliveryInfo() {
        cout << "Delivery type: Standard" << endl;
        cout << "Delivery location: "
             << customerLocation << endl;
    }
};


// Inheritance
class ExpressDelivery : public Delivery {

public:
    ExpressDelivery(string location) : Delivery(location) {
    }

    double getDeliveryCost() {
        return 5000;
    }

    void showDeliveryInfo() {
        cout << "Delivery type: Express" << endl;
        cout << "Delivery location: "
             << customerLocation << endl;
    }
};


// Discount Function
double calculateDiscount(double subtotal) {

    if (subtotal >= 200000) {
        return subtotal * 0.20;
    }
    else if (subtotal >= 100000) {
        return subtotal * 0.10;
    }
    else if (subtotal >= 50000) {
        return subtotal * 0.05;
    }

    return 0;
}


// Main Function
int main() {

    vector<Product> store;

    store.push_back(Product(1, "Headphones", 25000));
    store.push_back(Product(2, "Keyboard", 30000));
    store.push_back(Product(3, "Mouse", 15000));
    store.push_back(Product(4, "Smart Watch", 75000));
    store.push_back(Product(5, "Backpack", 40000));
    store.push_back(Product(6, "Power Bank", 35000));

    ShoppingCart cart;

    int choice;

    cout << "==================================" << endl;
    cout << "       EASY SHOP ONLINE STORE     " << endl;
    cout << "==================================" << endl;

    do {

        cout << "\n1. Show products" << endl;
        cout << "2. Add product to cart" << endl;
        cout << "3. Remove product from cart" << endl;
        cout << "4. Show shopping cart" << endl;
        cout << "5. Checkout" << endl;
        cout << "0. Exit" << endl;

        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {

            cout << "\n---------- PRODUCTS ----------" << endl;

            cout << left << setw(8) << "ID"
                 << setw(20) << "Name" << "Price" << endl;

            for (int i = 0; i < store.size(); i++) {
                store[i].display();
            }
        }

        else if (choice == 2) {

            int id, quantity;

            cout << "Enter product ID: ";
            cin >> id;

            cout << "Enter quantity: ";
            cin >> quantity;

            cart.addProduct(id, quantity, store);
        }

        else if (choice == 3) {

            int id;

            cout << "Enter product ID to remove: ";
            cin >> id;

            cart.removeProduct(id);
        }

        else if (choice == 4) {

            cart.displayCart();
        }

        else if (choice == 5) {

            if (cart.isEmpty()) {

                cout << "Your cart is empty. Add products first."
                     << endl;
            }

            else {

                string location;
                int deliveryChoice;

                cout << "Enter your city / location: ";

                cin.ignore();
                getline(cin, location);

                cout << "\nChoose delivery type:" << endl;
                cout << "1. Standard delivery (3000 IQD)" << endl;
                cout << "2. Express delivery (5000 IQD)" << endl;

                cout << "Your choice: ";
                cin >> deliveryChoice;

                Delivery* delivery;

                if (deliveryChoice == 2) {
                    delivery = new ExpressDelivery(location);
                }
                else {
                    delivery = new StandardDelivery(location);
                }

                double subtotal = cart.calculateSubtotal();

                double discount = calculateDiscount(subtotal);

                double deliveryCost = delivery->getDeliveryCost();

                // Free delivery for orders of 150000 IQD or more
                if (subtotal >= 150000) {
                    deliveryCost = 0;
                }

                double finalTotal =
                    subtotal - discount + deliveryCost;

                cout << "\n========== FINAL INVOICE =========="
                     << endl;

                cart.displayCart();

                delivery->showDeliveryInfo();

                if (subtotal >= 150000) {
                    cout << "Delivery discount: FREE" << endl;
                }

                cout << "Subtotal: "
                     << fixed << setprecision(0)
                     << subtotal << " IQD" << endl;

                cout << "Product discount: "
                     << discount << " IQD" << endl;

                cout << "Delivery cost: "
                     << deliveryCost << " IQD" << endl;

                cout << "Final total: "
                     << finalTotal << " IQD" << endl;

                cout << "Thank you for shopping with Easy Shop!"
                     << endl;

                delete delivery;
            }
        }

        else if (choice == 0) {

            cout << "Thank you. Goodbye!" << endl;
        }

        else {

            cout << "Invalid choice. Try again." << endl;
        }

    } while (choice != 0);

    return 0;
}
