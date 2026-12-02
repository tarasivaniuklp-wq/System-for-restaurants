#ifndef MODELS_HPP
#define MODELS_HPP

#include <iostream>
#include <string>
#include <vector>
#include <random>       
#include "json.hpp"     

using namespace std;
using json = nlohmann::json;

class IPricingStrategy {
public:
    virtual ~IPricingStrategy() {}
    virtual double calculate_price(double base_price) const = 0;
};

class RegularPricing : public IPricingStrategy {
    double calculate_price(double base_price) const override {
        return base_price;
    }
};

class VipPricing : public IPricingStrategy {
    double calculate_price(double base_price) const override {
        return base_price * 0.9;
    }
};

class StaffPricing : public IPricingStrategy {
    double calculate_price(double base_price) const override {
        return base_price * 0.5;
    }
};

class User {
    protected:
        IPricingStrategy* pricing_strategy;
        string password;
        int id = 0;
        string random_part(int length) {
            const string chars =
            "abcdefghijklmnopqrstuvwxyz"
                "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                "0123456789";

            static random_device rd;
            static mt19937 gen(rd());
            uniform_int_distribution<> dist(0, chars.size() - 1);

            string res;
            for(int i = 0; i < length; i++)
                res += chars[dist(gen)];
            return res;
        }

    public:
        string name;
        
        
        virtual void generate_password() = 0;

        User(string n = "", string p = "") : name(n), password(p), pricing_strategy(new RegularPricing()) {}

        void set_strategy(IPricingStrategy* new_strategy) {
            delete pricing_strategy;
            pricing_strategy = new_strategy;
        }
        IPricingStrategy* get_pricing_strategy() const { 
            return pricing_strategy; 
        }   
        double get_final_cost(double base_price) {
            return pricing_strategy->calculate_price(base_price);
        }
        
        string get_password() const {
            return password;
        }
        string get_name() const {
            return name;
        }
        void set_password(const string& p){
            password = p;
        }
        int get_id() const { 
            return id;
        }
        void set_id(int new_id) {
            id = new_id;
        }
        string get_status() const {
            if(password.empty()) return "Unknown";
            if(password[0] == 'C') return "Customer";
            if(password[0] == 'V') return "VIP_customer";
            if(password[0] == 'A') return "Admin";
            return "Unknown";
        }
        
        virtual void show_permissions() const = 0;
        virtual json to_json() const = 0;
        
        virtual ~User() {delete pricing_strategy;}
};

class AdminUser : public User{
    public:
    AdminUser(string n, string p = "") : User(n, p) {      
        if (password.empty()) { 
            generate_password();
        }
    }
    
    void generate_password() override {
        password = "A-" + random_part(8);
    }
    void show_permissions() const override{
        cout << "Admin permissions:\n";
        cout << "- Manage menu\n";
        cout << "- Hire / fire employees\n";
        cout << "- View statistics\n";
        cout << "- Full system access\n";
    }
    json to_json() const override{
        json j;
        j["Status"]="Admin";
        j["name"]=name;
        j["password"]=password;
        return j;
    }
};

class VIPUser : public User{
    public:
    VIPUser(string n = "", string p = "") : User(n, p) {}
    void generate_password() override {
        password = "V-" + random_part(8);
    }

    void show_permissions() const override {
        cout << "VIP permissions:\n";
        cout << "- Priority service\n";
        cout << "- Personal discounts\n";
        cout << "- Access to special menu\n";
    }
    json to_json() const override{
        json j;
        j["Status"]="VIP_customer";
        j["name"]=name;
        j["password"]=password;
        return j;
    }
};

class CustomerUser : public User{
    public:
    CustomerUser(string n = "", string p = "") : User(n, p) {}
    void generate_password() override {
        password = "C-" + random_part(6);
    }

    void show_permissions() const override {
        cout << "Customer permissions:\n";
        cout << "- View menu\n";
        cout << "- Make orders\n";
        cout << "- Use basic discounts\n";
    }
    json to_json() const override{
        json j;
        j["Status"]="Customer";
        j["name"]=name;
        j["password"]=password;
        return j;
    }
};

class Staff{
    public:
        virtual int get_id() = 0;
        virtual void set_id(int new_id) = 0;
        virtual string get_role() = 0;
        virtual void work() = 0;
        virtual int get_salary() = 0;
        virtual void set_salary(long long new_salary) = 0;
        virtual string get_name() = 0;
        virtual string get_dish() = 0;
        virtual json to_json() = 0;
        virtual ~Staff(){}
    };
class Waiter : public Staff{
    private:
        int id = 0; 
        string dish_cat;
        string name;
        int salary;
    public:
        Waiter(string dish_cat_, string name_, int salary_){
            dish_cat=dish_cat_;
            name=name_;
            salary=salary_;
        }
        void work() override{
            cout<<"Your order ("<< dish_cat <<") will be served by waiter "<< name <<" in 5 minutes."<<endl;
        }
        int get_salary() override{
            return salary;
        }
        void set_salary(long long new_salary) override{
            salary=new_salary;
        }
        string get_name() override{
            return name;
        }
        string get_dish() override{
            return dish_cat;
        }
        int get_id() override{
             return id;
            }
        void set_id(int new_id) override{
             id = new_id;
            }
        string get_role() override{ 
            return "Waiter"; 
        }
        json to_json() {
            json j;
            j["type"] = "Waiter";
            j["name"] = name;
            j["salary"] = salary;
            j["dish_cat"] = dish_cat;
            return j;
        }
};
class Cook : public Staff{
    private:
        string dish_cat;
        string name;
        int salary;
        int id = 0;
    public:
        Cook(string dish_cat_,string name_, int salary_){
            dish_cat=dish_cat_;
            name=name_;
            salary=salary_;
        }
        void work() override{
            cout<<"Chef "<< name<<" is a professional in prepering "<< dish_cat <<endl;
        }
        int get_salary() override{
            return salary;
        }
        void set_salary(long long new_salary) override{
            salary=new_salary;
        }
        string get_name() override{
            return name;
        }
        string get_dish() override{
            return dish_cat;
        }
        int get_id() override{
             return id;
            }
        void set_id(int new_id) override{
             id = new_id;
            }
        string get_role() override{ 
            return "Cook"; 
        }
        json to_json() {
            json j;
            j["type"] = "Cook"; 
            j["name"] = name;
            j["salary"] = salary;
            j["dish_cat"] = dish_cat;
            return j;
        }

    };
class MenuItem{
    public:
    virtual void show()=0;
        virtual int get_id() = 0;
        virtual void set_id(int id) = 0;
        virtual string get_name() = 0;
        virtual ~MenuItem(){}
        virtual json to_json() = 0;
        virtual double get_cost() = 0;
        virtual string get_category() = 0;
        virtual map<string, double> get_resipt()=0;
        virtual void add_ing(string ing, double amount) = 0; 
};


class Dish : public MenuItem{
    private:
        int id;
        string name;
        double cost;
        string category;
        map<string, double> resipt;
    public:
        Dish(string name_, double cost_, string category_ = "General") { 
            name = name_;
            cost = cost_;
            category = category_;
        }
        int get_id() override {
            return id;
        }
        void set_id(int id_) override {
            this->id=id_;
        }
        void show() override{
            cout<<name<<" - "<<cost<<" USD";
        }
        string get_name() override{
            return name;
        } 
        double get_cost() override {
            return cost;
        }
        string get_category() override {
            return this->category;
        }
        void add_ing(string ing, double amount) override{
            resipt[ing]=amount;
        }
        map<string, double> get_resipt() override {
            return resipt;
        }
        json to_json() {
            json j;
            j["type"] = "Dish";
            j["name"] = name;
            j["cost"] = cost;
            return j;
        }  
    };
    class Drink : public MenuItem{
        private:
        int id;
        string name;
        double cost;
        bool contains_alcohol;
        map<string, double> resipt;
        
        public:
        Drink(string name_, double cost_, bool contains_alcohol_){
            name=name_;
            cost=cost_;
            contains_alcohol=contains_alcohol_;
        }
        int get_id() override {
            return id;
        }
        void set_id(int id_) override {
            this->id=id_;
        }
        void show() override {
            if(contains_alcohol){
                cout<<name<<" - "<<cost<<" USD (contains_alcohol)";
            }else if(!contains_alcohol){
                cout<<name<<" - "<<cost<<" USD (non-alcoholic)";
            }
        }
        string get_name() override{
            return name;
        }
        double get_cost() override {
            return cost;
        }
        string get_category() override{
            return contains_alcohol ? "Alcohol" : "Soft Drink"; 
        }
        void add_ing(string ing, double amount) override {
            resipt[ing]=amount;
        }
        map<string, double> get_resipt() override {
            return resipt;
        }
    json to_json() {
        json j;
        j["type"] = "Drink";
        j["name"] = name;
        j["cost"] = cost;
        j["contains_alcohol"] = contains_alcohol;
        return j;
    }
};

class ProductKey {
    public:
        string category;
        int id;
        
        ProductKey(string cat = "", int i = 0) : category(cat), id(i) {}

        NLOHMANN_DEFINE_TYPE_INTRUSIVE(ProductKey, category, id)
        
        bool operator==(const ProductKey& other) const {
            return (this->category == other.category && this -> id == other.id);
        }
        
        friend ostream& operator<<(ostream& os, const ProductKey& pk) {
            os << "[" << pk.category << " #" << pk.id << "]";
            return os;
        }
};

class MenuItemDecorator : public MenuItem {
protected:
    MenuItem* _inner_item;
    int saved_id;
public:
    MenuItemDecorator(MenuItem* item) : _inner_item(item) {
            if (item) {
                this->saved_id = item->get_id(); 
            }
        }

    virtual ~MenuItemDecorator() { 
        delete _inner_item; 
    }
    int get_id() override { 
        if (_inner_item) return _inner_item->get_id(); 
        return 0;
    }
    
    void set_id(int _id) override {
        if (_inner_item) _inner_item->set_id(_id);
    }
    string get_name() override { return _inner_item->get_name(); }
    double get_cost() override { return _inner_item->get_cost(); }
    map<string, double> get_resipt() override { return _inner_item->get_resipt(); }

    void show() override { 
        _inner_item->show(); 
    }

    json to_json() override { 
        return _inner_item->to_json(); 
    }

    string get_category() override { 
        return _inner_item->get_category(); 
    }

    void add_ing(string name, double amount) override { 
        _inner_item->add_ing(name, amount); 
    }
};

class SauceAddon : public MenuItemDecorator {
public:
    SauceAddon(MenuItem* item) : MenuItemDecorator(item) {}

    string get_name() override {
        return _inner_item->get_name() + " (with saus)";
    }

    double get_cost() override {
        return _inner_item->get_cost() + 20.0;
    }
    int get_id() override { 
        if (_inner_item) return _inner_item->get_id(); 
        return 0;
    }
    
    void set_id(int _id) override {
        if (_inner_item) _inner_item->set_id(_id);
    }
};

class DoublePortion : public MenuItemDecorator {
public:
    DoublePortion(MenuItem* item) : MenuItemDecorator(item) {}

    string get_name() override { return "Double " + _inner_item->get_name(); }
    double get_cost() override { return _inner_item->get_cost() * 2.0; }
    int get_id() override { 
        if (_inner_item) return _inner_item->get_id(); 
        return 0;
    }
    
    void set_id(int _id) override {
        if (_inner_item) _inner_item->set_id(_id);
    }
    map<string, double> get_resipt() override {
        auto res = _inner_item->get_resipt();
        for (auto& [ing, amount] : res) {
            amount *= 2.0;
        }
        return res;
    }
};

class UsersFactory {
public:
    static User* create_user(const string& type, const string& name, const string& pass = "") {
        User* user = nullptr;

        if (type == "Admin"){
            user = new AdminUser(name);
            user->set_strategy(new StaffPricing());
        } 
        else if(type == "VIP_customer"){
            user = new VIPUser(name);
            user->set_strategy(new VipPricing());
        } 
        else if(type == "Customer"){
            user = new CustomerUser(name);
        }

        if(user){
            if (pass.empty()){
                user->generate_password();
            }else{
                user->set_password(pass);
            }
            return user;
        }
        Message::error("Unknown user type: " + type);
        return nullptr;
    }
};

class StaffFactory {
public:
    static Staff* hire_an_employee(const string& type, const string& cat, const string& name, int salary) {
        Staff* stf = nullptr;

        if (type == "Cook") {
            stf = new Cook(cat, name, salary);
        } 
        else if (type == "Waiter") {
            stf = new Waiter(cat, name, salary);
        } 

        if (stf) {
            return stf;
        }

        Message::error("Unknown staff category: " + type);
        return nullptr;
    }
};

class MenuItemFactory {
public:
    static MenuItem* create_item(const string& type, const string& name, int cost, const string& category) {
        if (type == "Drink") {
            bool is_alc = (category == "Alcohol");
            return new Drink(name, cost, is_alc);
        } 
        else if (type == "Dish") {
            return new Dish(name, cost, category);
        }

        Message::error("Unknown menu item type: " + type);
        return nullptr;
    }
};

class RestaurantResourceFactory {
public:
    static User* create_user(const string& type, const string& name, const string& pass = "") {
        return UsersFactory::create_user(type, name, pass);
    }

    static Staff* hire_staff(const string& type, const string& cat, const string& name, int salary) {
        return StaffFactory::hire_an_employee(type, cat, name, salary);
    }

    static MenuItem* create_item(const string& type, const string& name, int cost, const string& cat) {
        return MenuItemFactory::create_item(type, name, cost, cat);
    }
};

#endif