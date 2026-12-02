#ifndef SYSTEMS_HPP
#define SYSTEMS_HPP

#include <vector>
#include <map>
#include <string>
#include <algorithm>
#include "Models.hpp"

using namespace std;

template <typename K, typename V>

class Inventory {
    private:
        struct Node{
            K key;
            V value;
            Node* next;
            Node(K k, V v){
                key=k;
                value=v;
                next=nullptr;
            }
        };
        Node* head;
    public:
        Inventory(){
            head=nullptr;
        }
        void put(K key, V value){
            Node* temp = head;
            while(temp!=nullptr){
                if(temp -> key == key){
                    temp -> value = value;
                    return;
                }
                temp=temp->next;
            }
            Node* new_node= new Node(key, value);
            new_node->next=head;
            head=new_node;
        }
        void display(){
            Node* temp = head;
            if(temp==nullptr){
                cout<<"Inventory is empty!"<<endl;
                return;
            }
            while(temp!=nullptr){
                Message::info("Item: "+temp->key.category+" | Amount: "+to_string(temp->value));
                temp=temp->next;
            }
        }
        void get(K key){
            Node* temp = head;
            if(temp==nullptr){
                Message::info("Inventory is empty!");
                return;
            }
            while(temp!=nullptr){
                if(temp->key==key){
                    Message::info("Item: " + temp->key.category + " | Amount: " + to_string(temp->value));
                    return;
                }
                temp=temp->next;
            }
            Message::error("Item not found!");
        }
        void remove(K key){
            if(head!=nullptr&&head->key==key){
                Node* temp = head;
                head=head->next;
                delete temp;
                cout<<"Successfully deleted!"<<endl;
                return;
            }
            Node* cur=head;
            while(cur != nullptr && cur->next != nullptr){
                if(cur->next->key==key){
                    Node* to_delete=cur->next;
                    cur->next=to_delete->next;
                    delete to_delete;
                    cout<<"Successfully deleted!"<<endl;
                    return;
                }
                cur=cur->next;
            }
            cout<<"Item not found!"<<endl;
        }
        void clear_all() {
            Node* current = head;
            while (current != nullptr) {
                Node* nextNode = current->next;
                delete current;
                current = nextNode;
            }
            head = nullptr;
        }
        vector<pair<K,V>> get_all(){
            vector<pair<K,V>> inventory;
            Node* cur=head;
            while (cur!=nullptr)
            {
                inventory.push_back({cur->key, cur->value});
                cur=cur->next;
            }
            return inventory;
        }
        V get_amount(string name) {
            Node* temp = head;
            while(temp != nullptr) {
                if(temp->key.category == name) { 
                    return temp->value;
                }
                temp = temp->next;
            }
            return 0;
        }
        void reduce_amount(string name, double amount) {
            Node* temp = head;
            while(temp != nullptr) {
                if(temp->key.category == name) {
                    temp->value -= amount;
                    return;
                }
                temp = temp->next;
            }
        }
        json to_json(){
            json j= json::array();
            Node* cur=head;
            while(cur!=nullptr){
                json item;
                item["Key"]=cur->key;
                item["Value"]=cur->value;
                j.push_back(item);
                cur=cur->next;
            }
            return j;
        }

        void from_json(json j){
            while (head!=nullptr)
            {
                Node* temp= head;
                head=head->next;
                delete temp;
            }
            
            for(auto item :  j){
                put(item["Key"], item["Value"]);
            }
        }

        ~Inventory() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
};
class Order{
    private:

        int total=0;
        int waiter_id = 1;
        int user_id = 0;
        vector<MenuItem*> order_list;
    public:
        void set_waiter_id(int id) { waiter_id = id; }
        int get_waiter_id() const { return waiter_id; }
        int get_user_id() const { return user_id; }
        const vector<MenuItem*>& get_items() const { return order_list; }
        void set_user(int id) { user_id = id; }
        void add_item(MenuItem* item) {
            if (item) {
                order_list.push_back(item);
            }
        }
        bool add_to_order(MenuItem* item, User* current_user, Inventory<ProductKey, double>& inv) {
            if (!item) return false;

            auto recipe = item->get_resipt();
            
            for (auto const& [ing_name, amount_needed] : recipe) {
                if (inv.get_amount(ing_name) < amount_needed) {
                    Message::error("Not enough " + ing_name);
                    return false; 
                }
            }

            for (auto const& [ing_name, amount_needed] : recipe) {
                inv.reduce_amount(ing_name, amount_needed); 
            }

            order_list.push_back(item);

            double base_price = item->get_cost(); 
            double final_price = current_user->get_pricing_strategy()->calculate_price(base_price);
            
            total += final_price;
            return true;
        }
        bool create_order(vector<MenuItem*>& menu, string item_name, User* current_user, Inventory<ProductKey, double>& inv) {
            for (auto it = menu.begin(); it != menu.end(); ++it) {
                if ((*it)->get_name() == item_name) {
                    
                    auto recipe = (*it)->get_resipt(); 
                    
                    for (auto const& [ing_name, amount_needed] : recipe) {
                        double available = inv.get_amount(ing_name);
                        if (available < amount_needed) {
                            Message::error("Not enough " + ing_name + " in inventory! (Need: " + 
                                        to_string(amount_needed) + ", Available: " + to_string(available) + ")");
                            return false; 
                        }
                    }

                    for (auto const& [ing_name, amount_needed] : recipe) {
                        inv.reduce_amount(ing_name, amount_needed); 
                    }

                    order_list.push_back(*it);

                    double base_price = (*it)->get_cost();
                    double final_price = current_user->get_pricing_strategy()->calculate_price(base_price);
                    
                    total += final_price;

                    Message::info("Order placed! Enjoy your " + item_name);
                    Message::info("Successfully added " + item_name + " (Base: " + to_string(base_price) + 
                                ", Your price: " + to_string(final_price) + ")");
                    
                    return true;
                }
            }
            
            Message::error("Item '" + item_name + "' not found in menu.");
            return false;
        }
        int get_total(){
            return total;
        }
        void show_order(){
            if(!empty(order_list)){
                int i=1;
                for(auto item : order_list){
                    cout<<i<<". ";
                    item->show();
                    cout<<endl;
                    i++;
                }
            }else{
                cout<<"You haven't ordered anything yet!"<< endl;
            }
        }          
    };
class RestaurantSystem{
    private:
        vector<Staff*> employee;
        vector<MenuItem*> menu;
        vector<Order*> all_orders_history;
        int sum_salary=0;
    public:
        vector<Staff*>& get_employees() { return employee; }
        vector<MenuItem*>& get_menu() { return menu; }
        void add_employee(Staff* person){
            sum_salary+=person->get_salary();
            employee.push_back(person);
        }
        void add_menu_item(MenuItem* item){
            menu.push_back(item);
        }
        static void show_menu(vector<MenuItem*> Menu){
            int i=1;
            for(auto item : Menu){
                cout<<i<<". ";
                item->show();
                cout<<endl;
                i++;
            }
        }
        long long show_sal(){
            cout<<"You should pay a salary: "<<sum_salary<<" USD";
            return sum_salary;
        }
        void run_all_employees(){
            if(employee.empty()){
                cout<<"You should to hire employee first..."<<endl;
            }
            else{
                for(auto e : employee){
                e->work();
            }
            } 
        }

        MenuItem* get_item_by_name(string name) {
            for (auto item : menu) {
                if (item->get_name() == name) {
                    return item;
                }
            }
            return nullptr;
        }

        void delete_menu_item(const string& item_name) {
            for(auto it = menu.begin(); it != menu.end(); it++) {
            if((*it)->get_name() == item_name) {
                delete *it;              
                menu.erase(it);          
                cout << "Dish deleted successfully!" << endl;
                return;                  
            }
        }
        cout << "Dish not found!" << endl;
    }
    void delete_employee(const string &item_name){
        for(auto it = employee.begin(); it != employee.end(); it++){
            if((*it)->get_name()==item_name){
                sum_salary-=(*it)->get_salary();
                delete *it;
                employee.erase(it);
                cout<<"Emploee delete suscssesfuly!"<<endl;
                return;
            }
        }
        cout << "Emploee not found!" << endl;
    }
    void sort_menu(){
        vector<MenuItem*> menu_whith_filter = menu;
        sort(menu_whith_filter.begin(), menu_whith_filter.end(), [](MenuItem* a, MenuItem* b){
            return a->get_cost()< b->get_cost();
        }
        );
        show_menu(menu_whith_filter);
    }
    const vector<Order*>& get_all_orders() { return all_orders_history; }
    void add_to_history(Order* o) { all_orders_history.push_back(o); }
    bool can_cook_and_spend(MenuItem* item, Inventory<ProductKey, double>& inv) {
        auto receipt = item->get_resipt();
        for (auto const& [ing_name, amount_needed] : receipt) {
            double in_stock = inv.get_amount(ing_name);
            if (in_stock < amount_needed) {
                Message::error("Not enough " + ing_name + " for " + item->get_name() + 
                            " (Need: " + to_string(amount_needed) + ", Have: " + to_string(in_stock) + ")");
                return false; 
            }
        }
        for (auto const& [ing_name, amount_needed] : receipt) {
            double current = inv.get_amount(ing_name);
            inv.put(ProductKey(ing_name, 0), current - amount_needed); 
        }
        
        return true;
    }
    //     void load_from_json(json &j){
    //     for(auto e : employee) delete e;
    //     for(auto m : menu) delete m;
    //     employee.clear();
    //     menu.clear();
    //     sum_salary = 0;

    //     // Завантаження меню
    //     for(auto& item : j["menu"]){
    //         string type = item["type"];
    //         if(type == "Dish"){
    //             add_menu_item(new Dish(item["name"], item["cost"], item["category"]));
    //         }else if(type == "Drink"){
    //             add_menu_item(new Drink(item["name"], item["cost"], item["contains_alcohol"]));
    //         }
    //     }

    //     // Завантаження працівників
    //     for(auto& e : j["employees"]){
    //         string type = e["type"];
    //         if(type == "Waiter"){
    //             add_employee(new Waiter(e["dish_cat"], e["name"], e["salary"]));
    //         }else if(type == "Cook"){
    //             add_employee(new Cook(e["dish_cat"], e["name"], e["salary"]));
    //         }
    //     }
    // }
    ~RestaurantSystem(){
        for(auto e : employee) delete e;
        for(auto m : menu) delete m;
        for(auto o : all_orders_history) delete o;
    }
};

class UserSystem{
    private:
        vector<User*> users_list;
    public:
    vector<User*>& get_users (){
        return users_list;
    }
        void add_user(User* user){
            if (user->get_password().empty()) {
                user->generate_password();
            }
            users_list.push_back(user);
        }

        User* find_user(const string& name){
            for(auto u : users_list){
                if(u->name == name)
                    return u;
                }
            return nullptr;
        }
        
        User* log_in(string name, string password) {
            User* user = find_user(name);
            
            if (!user) {
                Message::error("User not found!");
                return nullptr;
            }
            
            if (password == user->get_password()) {
                Message::info("Successfully logged in!");
                user->show_permissions();               
                return user; 
            }            
            Message::error("Wrong password!");
            return nullptr;
        }

        User* create_new_ac(const string name, const string status){
            while (true){
                if(status=="VIP_customer"){
                    User* user = RestaurantResourceFactory::create_user("VIP_customer", name, "");
                    if(user){
                        cout<<"You should pay 100$ (per month)\n"<<endl;
    //тут може бути згодом логіка оплати
                        cout<<"The funds have been successfully debited from the account!\n";cout << "Press ENTER to confirm 100$ debiting...";
                        add_user(user);
                        return user;
                    }
                }
                if(status=="Customer"){
                    User* user = RestaurantResourceFactory::create_user("Customer", name, "");
                    if(user){
                        add_user(user);
                        return user;
                    }
                    return nullptr;
                }
            }
            return nullptr; 
        }   

        // void load_from_json(const json& j) {
        //     for (auto u : users_list) delete u;
        //     users_list.clear();
            
        //     for (auto& item : j) {
        //         User* user = nullptr; 

        //         if (item["Status"] == "Admin") user = new AdminUser;
        //         else if (item["Status"] == "VIP_customer") user = new VIPUser;
        //         else if (item["Status"] == "Customer") user = new CustomerUser;
                
        //         if (user) {
        //             user->name = item["name"];
        //             user->set_password(item["password"]);
        //             users_list.push_back(user);
        //         }
        //     }
        // }
        ~UserSystem(){
            for( auto a : users_list){
                delete a;
            }
        }
    };



#endif