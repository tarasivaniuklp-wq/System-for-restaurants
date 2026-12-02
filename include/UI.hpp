#ifndef UI_HPP
#define UI_HPP

#include <iostream>
#include <string>
#include "Utils.hpp"

class UI {
public:
    static void show_banner() {
        cout << "\n==============================\n";
        cout << "   RESTAURANT CLOUD SYSTEM    \n";
        cout << "==============================\n";
    }
    static bool confirm_exit(){
        cout<<"Are you sure you want to exit? (0.No/1.Yes): ";
        return Validator::get_safe_int();
    }
    static string get_auth_choice() {
        cout << "\nTo continue: LOG IN | NEW CUSTOMER | EXIT\nChoice: ";
        string choice;
        if (cin.peek() == '\n' || cin.peek() == ' ') cin.ignore(); 
        getline(cin, choice);
        return choice;
    }
    static pair<string, pair<string, string>> get_login_credentials() {
        string name, password, status_choice;
        cout << "Enter your nickname: ";
        getline(cin >> ws, name);
        cout << "Enter your password: ";
        getline(cin >> ws, password);
        
        cout << "Enter status (1. Admin | 2. VIP_customer | 3. Customer): ";
        if (cin.peek() == '\n') cin.ignore();
        getline(cin, status_choice);

        string status;
        if (status_choice == "1") status = "Admin";
        else if (status_choice == "2") status = "VIP_customer";
        else status = "Customer";

        return {status, {name, password}};
    }
    static pair<string, string> get_registration_data() {
        string name;
        if (cin.peek() == '\n') cin.ignore();
        cout << "--- New Registration ---\n";
        cout << "Enter your nickname: ";
        getline(cin, name);
        
        cout << "Choose your membership: Customer (Standard) | VIP_customer (Premium): ";
        string status;
        getline(cin, status);

        return {name, status};
    }

    static string get_order_input() {
        cout << "\n--- PLACING AN ORDER ---\n";
        cout << "Enter the name of the dish or drink: ";
        string item;
        getline(cin >> ws, item);
        if(Validator::is_input_safe(item)) return item;
        else return "";
    }

    static int show_order_menu() {
        cout << "\n=== Order menu ===\n";
        cout << "1. Create order\n2. Show order\n3. Count total sum\n4. Finish & Exit\n";
        cout << "Your choice: ";
        return Validator::get_safe_int();
    }
    static int show_user_menu() {
        cout << "\n=== SELECT AN OPTION ===\n"
            << "1. Show menu\n"
            << "2. Sort menu\n"
            << "3. To order\n"
            << "4. Log out\n"
            << "0. Exit\n"
            << "Your choice: ";
        return Validator::get_safe_int();
    }
    static int show_inventory_menu() {
        cout << "\n=== INVENTORY MANAGEMENT (Custom Class Key) ===" << endl;
        cout << "1. Add/Update ingredient" << endl;
        cout << "2. Get amount by Category & ID" << endl;
        cout << "3. Remove ingredient" << endl;
        cout << "4. Show all inventory" << endl;
        cout << "0. Back" << endl;
        cout << "Your choice: ";
        return Validator::get_safe_int();
    }

    static string get_item_name_input(){
        cout<<"Enter item name: ";
        string name;
        getline(cin >> ws, name);
        if(Validator::is_input_safe(name)) return name;
        return "?";
    }
    static pair<string, int> get_product_key_input() {
        string cat;
        int id;
        cout << "Enter category: "; 
        getline(cin >> ws, cat);
        cout << "Enter ID: "; 
        id = Validator::get_safe_int();
        return {cat, id};
    }

    static double get_amount_input() {
        cout << "Enter amount: ";
        double amount;
        if (cin.peek() == '\n') cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin>>amount;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return amount;
    }
    static string get_ingredient_name(const string& dishName) {
        cout << "\n--- Adding recipe for: " << dishName << " ---" << endl;
        cout << "Enter ingredient name (or 'stop' to finish): ";
        string name;
        getline(cin >> ws, name);
        return name;
    }

    static double get_ingredient_amount() {
        cout << "Enter amount needed: ";
        double amount;
        if (cin.peek() == '\n') cin.ignore(numeric_limits<streamsize>::max(), '\n');
        while (!(cin >> amount)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            Message::error("Invalid amount! Try again:");
        }
        return amount;
    }
    static int show_admin_menu() {
        cout << "\n=== ADMIN PANEL ===\n"
             << "1. Add dish\n2. Add Drink\n3. Hire staff\n"
             << "4. Send everyone to work\n5. Show menu\n6. Count salary\n"
             << "7. Edit (Locked)\n8. Delete\n9. Log out\n10. Dictionary\n"
             << "Choice: ";
        return Validator::get_safe_int();
    }

    static void get_menu_item_base_data(string& name, int& cost) {
        cout << "Enter name: "; getline(cin >> ws, name);
        cout << "Enter cost: "; cost = Validator::get_safe_int();
    }

    static int get_alcohol_choice() {
        cout << "Is this alcohol? (1. Yes / 2. No): ";
        return Validator::get_safe_int();
    }

    static int get_staff_type() {
        cout << "Hire: 1. Waiter / 2. Cook: ";
        return Validator::get_safe_int();
    }

    static void get_staff_data(string& name, int& sal, string& specialization) {
        cout << "Enter name: "; getline(cin >> ws, name);
        cout << "Enter salary: "; sal = Validator::get_safe_int();
        cout << "Enter specialization (dish category): "; getline(cin >> ws,specialization);
    }
    };

#endif