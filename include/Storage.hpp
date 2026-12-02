#ifndef STORAGE_HPP
#define STORAGE_HPP

#include <iostream>
#include <vector>
#include <memory>
#include<unordered_map>
#include <pqxx/pqxx>
#include "Models.hpp"

using namespace std;

class MenuItem;
class Order;
class RestaurantSystem;
class UserSystem;
template <typename K, typename V> class Inventory;
class ProductKey;

class IStorage{
    public:
    virtual ~IStorage()=default;
    virtual void save(RestaurantSystem &rs, UserSystem &us, Inventory<ProductKey, double>& inv)=0;
    virtual void load(RestaurantSystem &rs, UserSystem &us, Inventory<ProductKey, double>& inv)=0;
};

class PostgresStorage : public IStorage {
private:
    string conn_str;
    map<string, int> menu_id_map;
    map<string, int> inventory_id_map;
    map<int, int> user_id_map;
public:
    PostgresStorage(std::string s) : conn_str(s) {}

    void save(RestaurantSystem &rs, UserSystem &us, Inventory<ProductKey, double>& inv) override {
        try {
            pqxx::connection c(conn_str);
            pqxx::work txn(c);

            // 0. Очищення  
            txn.exec("TRUNCATE Users, Inventory, Categories, Menu, Staff, Recipe_Items CASCADE;");

            // 1. Збереження Користувачів
            for (auto const& user : us.get_users()) {
                int old_id = user->get_id(); 
                
                auto res = txn.exec_params(
                    "INSERT INTO Users (username, password_hash, role) VALUES ($1, $2, $3) RETURNING id",
                    user->get_name(), user->get_password(), user->get_status()
                );
                
                int new_db_id = res[0][0].as<int>(); 
                user->set_id(new_db_id);             
                
                user_id_map[old_id] = new_db_id;    
            }

            // 2. Збереження Складу
            inventory_id_map.clear();
            for (auto const& [key, quantity] : inv.get_all()) {
                auto res = txn.exec_params(
                    "INSERT INTO Inventory (name, quantity) VALUES ($1, $2) RETURNING id",
                    key.category, quantity
                );
                inventory_id_map[key.category] = res[0][0].as<int>();
            }

            // 3. Категорії та Меню
            menu_id_map.clear();
            for (auto const& item : rs.get_menu()) {
                auto res = txn.exec_params(
                    "INSERT INTO Categories (name) VALUES ($1) ON CONFLICT (name) DO UPDATE SET name=EXCLUDED.name RETURNING id",
                    item->get_category()
                );
                int cat_id = res[0][0].as<int>();

                auto m_res = txn.exec_params(
                    "INSERT INTO Menu (name, price, category_id) VALUES ($1, $2, $3) RETURNING id",
                    item->get_name(), item->get_cost(), cat_id
                );
                
                int new_db_dish_id = m_res[0][0].as<int>();
                item->set_id(new_db_dish_id); 
                menu_id_map[item->get_name()] = new_db_dish_id;
            }
            // 4. Збереження ПЕРСОНАЛУ (Отримуємо нові ID)
            vector<int> waiter_ids;
            for (auto member : rs.get_employees()) {
                auto res = txn.exec_params(
                    "INSERT INTO Staff (name, role, salary) VALUES ($1, $2, $3) RETURNING id",
                    member->get_name(), member->get_role(), member->get_salary()
                );
                int new_db_id = res[0][0].as<int>();
                member->set_id(new_db_id); 

                if (member->get_role() == "Waiter") {
                    waiter_ids.push_back(new_db_id);
                }
            }

            // 5. Збереження ЗАМОВЛЕНЬ 
            if (!rs.get_all_orders().empty() && !waiter_ids.empty()) {
            int waiter_idx = 0;
            for (auto const& order : rs.get_all_orders()) {
                int real_user_id = user_id_map[order->get_user_id()]; 

                auto res = txn.exec_params(
                    "INSERT INTO Orders (user_id, waiter_id, status) VALUES ($1, $2, $3) RETURNING id",
                    real_user_id, waiter_ids[waiter_idx], "Completed"
                );
                int db_order_id = res[0][0].as<int>();

                for (auto const& item : order->get_items()) {
                    int db_dish_id = item->get_id(); 

                    txn.exec_params(
                        "INSERT INTO Order_Details (order_id, dish_id, quantity) VALUES ($1, $2, $3)",
                        db_order_id, db_dish_id, 1
                    );
                }
                waiter_idx = (waiter_idx + 1) % waiter_ids.size(); 
            }
        }

            // 6. Збереження Рецептів
            for (auto const& item : rs.get_menu()) {
                int db_dish_id = item->get_id(); 

                for (auto const& [ing_name, amount] : item->get_resipt()) {
                    txn.exec_params(
                        "INSERT INTO Recipe_Items (dish_id, ingredient_id, amount_needed) "
                        "SELECT $1, id, $2 FROM Inventory WHERE name = $3",
                        db_dish_id, amount, ing_name
                    );
                }
            }

            txn.commit();
            cout << "SUCCESS: Master synchronization complete!" << endl;

        } catch (const std::exception &e) {
            cerr << "CRITICAL SAVE ERROR: " << e.what() << endl;
        }
    }

    void load(RestaurantSystem &rs, UserSystem &us, Inventory<ProductKey, double>& inv) override {
        try {
            pqxx::connection c(conn_str);
            pqxx::work txn(c); 
            
            for(auto item : rs.get_menu()) delete item;
            rs.get_menu().clear();
            
            for(auto item : us.get_users()) delete item;
            us.get_users().clear();      
            for(auto item : rs.get_employees()) delete item;
            rs.get_employees().clear(); 

            inv.clear_all();
            menu_id_map.clear();
            inventory_id_map.clear();

            // 1. Завантаження Користувачів
            pqxx::result users_res = txn.exec("SELECT id, username, password_hash, role FROM Users");
            for (auto row : users_res) {
                User* user = RestaurantResourceFactory::create_user(
                    row["role"].as<string>(), 
                    row["username"].as<string>(), 
                    row["password_hash"].as<string>()
                );
                if(user){
                    user->set_id(row["id"].as<int>());
                    us.add_user(user);
                }
            }

            // 2. Завантаження Складу 
            pqxx::result inv_res = txn.exec("SELECT id, name, quantity FROM Inventory");
            for (auto row : inv_res) {
                ProductKey key(row["name"].as<string>(), row["id"].as<int>());
                inv.put(key, row["quantity"].as<double>());
                inventory_id_map[key.category] = row["id"].as<int>(); 
            }

            // 3. Завантаження Меню
            pqxx::result menu_res = txn.exec(
                "SELECT m.id, m.name, m.price, c.name as cat_name "
                "FROM Menu m JOIN Categories c ON m.category_id = c.id"
            );

            std::unordered_map<string, MenuItem*> fast_menu_lookup;

            for (auto row : menu_res) {
                string name = row["name"].as<string>();
                string cat = row["cat_name"].as<string>();
                double price = row["price"].as<double>();

                menu_id_map[name] = row["id"].as<int>(); 

                bool is_drink = (cat == "Drinks" || cat == "Alcohol" || cat == "Soft Drink");
                MenuItem* ma = RestaurantResourceFactory::create_item(is_drink ? "Drink" : "Dish", name, price, cat);
                
                if (ma) {
                    rs.add_menu_item(ma);
                    fast_menu_lookup[name] = ma; 
                }
            }

            // 4. Завантаження Персоналу
            pqxx::result staff_res = txn.exec("SELECT id, name, role, salary FROM Staff");
            for (auto row : staff_res) {
                Staff* member = RestaurantResourceFactory::hire_staff(
                    row["role"].as<string>(), "General", 
                    row["name"].as<string>(), row["salary"].as<int>()
                );
                if (member) {
                    member->set_id(row["id"].as<int>()); 
                    rs.add_employee(member);
                }
            }

            // 5. Завантаження Рецептів
            pqxx::result recipe_res = txn.exec(
                "SELECT m.name as dish_name, i.name as ing_name, r.amount_needed "
                "FROM Recipe_Items r "
                "JOIN Menu m ON r.dish_id = m.id "
                "JOIN Inventory i ON r.ingredient_id = i.id"
            );

            for (auto row : recipe_res) {
                string dish_name = row["dish_name"].as<string>();
                string ing_name = row["ing_name"].as<string>();
                double amount = row["amount_needed"].as<double>();

                if (fast_menu_lookup.find(dish_name) != fast_menu_lookup.end()) {
                    fast_menu_lookup[dish_name]->add_ing(ing_name, amount);
                }
            }

            txn.commit(); 
            Message::info("System synchronized.");
            cout << "SUCCESS: Data loaded from Neon Cloud!" << endl;

        } catch (const std::exception &e) {
            Message::error("LOAD ERROR: " + string(e.what()));
        }
    }
};

#endif
