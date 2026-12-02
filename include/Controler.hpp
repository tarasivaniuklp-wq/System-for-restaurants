#ifndef CONTROLLER_HPP
#define CONTROLLER_HPP

#include <iostream>
#include <string>
#include <memory>
#include <vector>

#include "include/Systems.hpp"
#include "include/Models.hpp"
#include "include/Storage.hpp"
#include "include/Utils.hpp"
#include "include/UI.hpp"

using namespace std;

class MenuController {
private:
    RestaurantSystem& rs;
    UserSystem& us;
    Inventory<ProductKey, double>& inv;
    IStorage& storage;

    User* session_user = nullptr;

public:
    MenuController(RestaurantSystem& _rs, UserSystem& _us, 
                   Inventory<ProductKey, double>& _inv, IStorage& _st)
        : rs(_rs), us(_us), inv(_inv), storage(_st) {}

    void load_data() {
        storage.load(rs, us, inv);
    }
    void save_data() {
        storage.save(rs, us, inv);
    }

    void run_main_loop() {
        UI::show_banner();
        while (true) {
            if (!session_user) {
                session_user = handle_authentication(); 
                if (!session_user) {
                    if (UI::confirm_exit()) break; 
                    else continue;
                }
            }

            if (session_user->get_status() == "Admin") {
                handle_admin_flow();
            } else {
                handle_user_flow();
            }
        }
    }
private:
    User* handle_authentication() {
        string choice = UI::get_auth_choice();
        
        if (choice == "EXIT") return nullptr;
        
        if(choice == "LOG IN"){
            pair<string, pair<string, string>> credentials = UI::get_login_credentials();
            
            User* user = us.log_in(credentials.second.first, credentials.second.second);
            
            if (user) {
                Message::info("Welcome back, " + user->get_name() + "!");
                user->show_permissions();
                return user; 
            } else {
                Message::error("Invalid name or password!");
                return nullptr;
            }
        }
        else if(choice=="NEW CUSTOMER"){
            pair<string, string> credentials = UI::get_registration_data();
            bool exists = false;
            for (auto u : us.get_users()) { 
                if (u->get_name() == credentials.first) {
                    exists = true;
                    break;
                }
            }

            if (exists) {
                Message::error("User " + credentials.first + " alreagy exists");
                Message::info("Please, create anither (exmpl, " + credentials.first + "123).");
                return nullptr;
            }
            User* user = us.create_new_ac(credentials.first, credentials.second);
            Message::info("Generated new secure password!");
            Message::info("Your password: " + user->get_password());
            return user;
        }
        else{
            Message::error("Wrong input!\n");
            return nullptr;
        }
        return nullptr; 
    }
    void handle_order_process() {
        bool staff_exists = false;
        for (auto s : rs.get_employees()) {
            if (s->get_role() == "Waiter") {
                staff_exists = true;
                break;
            }
        }

        if (!staff_exists) {
            Message::error("Unable to create order: no waiters on staff!");
            return;
        }

        Order* new_order = new Order();
        new_order->set_user(session_user->get_id());
        rs.show_menu(rs.get_menu());

        int choice;
        do {
            choice = UI::show_order_menu();

            switch (choice) {
                case 1: { 
                    string item_name = UI::get_item_name_input();
                    if (!Validator::is_input_safe(item_name)) continue;

                    MenuItem* base_item = nullptr;
                    for (auto item : rs.get_menu()) {
                        if (item->get_name() == item_name) {
                            base_item = item; 
                            break;
                        }
                    }

                    if (base_item) {
                        MenuItem* final_item = apply_user_decorations(base_item);

                        if (new_order->add_to_order(final_item, session_user, inv)) {
                            Message::info("Added to order: " + final_item->get_name());
                        }
                    } else {
                        Message::error("Item not found in menu.");
                    }
                    break;
                }
                case 2:
                    new_order->show_order(); 
                    break;
                case 3:
                    cout << "Your bill: " << new_order->get_total() << " USD" << endl;
                    break;
                case 4: 
                    if (!new_order->get_items().empty()) {
                        rs.add_to_history(new_order);
                        Message::info("Order sent to kitchen!");
                    } else {
                        delete new_order; 
                    }
                    break;
            }
        } while (choice != 4);
    }
    MenuItem* apply_user_decorations(MenuItem* item) {
        cout << "\n--- Customize your " << item->get_name() << " ---" << endl;
        cout << "1. Add Extra Sauce (+20 UAN)\n";
        cout << "2. Double Portion (+100% UAN)\n";
        cout << "0. Skip\n";
        cout << "Your choice: ";
        
        int choice = Validator::get_safe_int();
        
        if (choice == 1) {
            item = new SauceAddon(item);
            Message::info("Sauce added!");
        } else if (choice == 2) {
            item = new DoublePortion(item);
            Message::info("Portion doubled!");
        }
        return item;
    }
    void handle_user_flow() {
        int choice;
        do {
            choice = UI::show_user_menu();

            switch (choice) {
                case 1:
                    rs.show_menu(rs.get_menu()); 
                    break;
                case 2:
                    rs.sort_menu();
                    break;
                case 3:
                    handle_order_process(); 
                    break;
                case 4:
                    session_user = nullptr; 
                    return;
                case 0:
                    storage.save(rs, us, inv);
                    exit(0);
                default:
                    Message::error("Wrong input");
                    break;
            }
        } while (choice != 0);
    }
    void handle_inventory_management() {
        int choice;
        do {
            choice = UI::show_inventory_menu();

            if (choice >= 1 && choice <= 3) {
                auto keyData = UI::get_product_key_input();
                ProductKey key(keyData.first, keyData.second);

                if (choice == 1) {
                    double amount = UI::get_amount_input();
                    inv.put(key, amount);
                    Message::info("Ingredient updated successfully!");
                } 
                else if (choice == 2) { 
                    inv.get(key); 
                } 
                else if (choice == 3) { // Remove
                    inv.remove(key);
                    Message::info("Ingredient removed.");
                }
            } 
            else if (choice == 4) {
                inv.display();
            }
        } while (choice != 0);
    }
    void handle_recipe_addition(MenuItem* dish) {
        if (!dish) return;

        while (true) {
            string ingName = UI::get_ingredient_name(dish->get_name());
            
            if (ingName == "stop") break;
            if (!Validator::is_input_safe(ingName)) continue;

            double amount = UI::get_ingredient_amount();

            dish->add_ing(ingName, amount);
            
            Message::info("Added to recipe: " + ingName + " (" + to_string(amount) + ")");
        }
    }
    void handle_admin_flow() {
        int choice;
        do {
            choice = UI::show_admin_menu();
            switch (choice) {
                case 1: handle_add_dish(); break;
                case 2: handle_add_drink(); break;
                case 3: handle_hire_staff(); break;
                case 4: rs.run_all_employees(); break;
                case 5: rs.show_menu(rs.get_menu()); break;
                case 6: rs.show_sal(); break;
                case 7: Message::info("Feature temporarily disabled."); break;
                case 8: handle_delete_process(); break;
                case 9: {
                    session_user = nullptr; 
                    Message::info("Logged out successfully.");
                    return;
                }  
                case 10: handle_inventory_management(); break; 
                default: Message::error("Wrong input!"); break;
            }
        } while (choice != 9);
    }
    void handle_add_dish() {
        string name; int cost;
        UI::get_menu_item_base_data(name, cost);
        string cat; cout << "Enter dish category: "; cin >> cat;

        MenuItem* new_dish = RestaurantResourceFactory::create_item("Dish", name, cost, cat);
        handle_recipe_addition(new_dish);
        rs.add_menu_item(new_dish);
    }

    void handle_add_drink() {
        string name; int cost;
        UI::get_menu_item_base_data(name, cost);
        bool is_alco = (UI::get_alcohol_choice() == 1);

        MenuItem* new_drink = RestaurantResourceFactory::create_item("Drink", name, cost, is_alco ? "Alcohol" : "Soft Drink");
        handle_recipe_addition(new_drink);
        rs.add_menu_item(new_drink);
    }

    void handle_hire_staff() {
        int type = UI::get_staff_type();
        string name, spec; int sal;
        UI::get_staff_data(name, sal, spec);

        Staff* stf = RestaurantResourceFactory::hire_staff((type == 1 ? "Waiter" : "Cook"), spec, name, sal);
        rs.add_employee(stf);
        
        Message::info("Hired a new employee: " + name + " with salary " + to_string(sal));
    }

    void handle_delete_process() {
        cout << "Delete: 1. Menu Item / 2. Employee: ";
        int ch = Validator::get_safe_int();
        string targetName;
        cout << "Enter name to delete: "; cin >> targetName;

        if (ch == 1) rs.delete_menu_item(targetName);
        else if (ch == 2) rs.delete_employee(targetName);
    }
};

#endif