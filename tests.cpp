#define TESTING

#include "include/Utils.hpp"
#include "include/Models.hpp"
#include "include/Systems.hpp"
#include "include/Storage.hpp"

#include <iostream>
#include <vector>
#include <cassert>
#include <thread>
#include <chrono>
#include <sstream>
#include <memory>
#include <map>
#include <stdexcept>
#include<pqxx/pqxx>

using namespace std;

class StubStorage : public IStorage {
public:
    bool loadCalled = false;
    bool saveCalled = false;  

    void load(RestaurantSystem& rs, UserSystem& us, Inventory<ProductKey, double>& inv) override {
        loadCalled = true;
    }
    void save(RestaurantSystem& rs, UserSystem& us, Inventory<ProductKey, double>& inv) override {
        saveCalled = true;
    }
};

// 2. ТЕСТИ УТИЛІТ (UTILS)
void utils_tests() {
    cout << "\n=== [TEST] Utils (Validator & Discountable) started ===" << endl;

    // Валідатор
    assert(Validator::is_input_safe("SafeString123") == true);
    assert(Validator::is_input_safe("Hacker'; DROP TABLE;") == false);
    assert(Validator::is_input_safe("Bad\"Quotes\"") == false);

    // Знижки
    assert(Discountable::apply_discount(100, 10) == 90.0);
    assert(Discountable::apply_discount(200, 50) == 100.0);
    assert(Discountable::apply_discount(100, 150) == 0.0); 

    cout << "=== [OK] Utils tests passed ===" << endl;
}

// 3. ТЕСТИ ФАБРИКИ ТА СТРАТЕГІЙ
void factory_and_strategy_tests() {
    cout << "\n=== [TEST] Factory & Strategy started ===" << endl;

    // Створення користувачів
    User* admin = RestaurantResourceFactory::create_user("Admin", "Taras", "A-123");
    User* vip = RestaurantResourceFactory::create_user("VIP_customer", "Oleg", "V-456");
    User* cust = RestaurantResourceFactory::create_user("Customer", "Ivan", "C-789");

    assert(admin != nullptr && admin->get_status() == "Admin");
    assert(vip != nullptr && vip->get_status() == "VIP_customer");
    assert(cust != nullptr && cust->get_status() == "Customer");

    // Перевірка Стратегій
    double base_price = 100.0;
    assert(admin->get_final_cost(base_price) == 50.0);   
    assert(vip->get_final_cost(base_price) == 90.0);     
    assert(cust->get_final_cost(base_price) == 100.0);  

    // Фабрика меню
    MenuItem* drink = RestaurantResourceFactory::create_item("Drink", "Cola", 30, "Soft Drink");
    MenuItem* dish = RestaurantResourceFactory::create_item("Dish", "Pasta", 150, "Main");
    
    assert(drink->get_category() == "Soft Drink");
    assert(dish->get_cost() == 150);

    // Фабрика персоналу
    Staff* waiter = RestaurantResourceFactory::hire_staff("Waiter", "Drinks", "Anna", 500);
    Staff* cook = RestaurantResourceFactory::hire_staff("Cook", "Meat", "Gordon", 2000);
    
    assert(waiter->get_name() == "Anna");
    assert(cook->get_salary() == 2000);

    delete admin; delete vip; delete cust;
    delete drink; delete dish;
    delete waiter; delete cook;

    cout << "=== [OK] Factory & Strategy tests passed ===" << endl;
}

// 4. Тести декоратора
void decorator_tests() {
    cout << "\n=== [TEST] Decorator Pattern: Deep Integration Test ===" << endl;
    MenuItem* burger = RestaurantResourceFactory::create_item("Dish", "Burger", 100.0, "FastFood");
    
    burger->add_ing("Meat", 0.2); 
    burger->add_ing("Bread", 0.1);

    // 100 + 20 = 120
    MenuItem* burger_with_sauce = new SauceAddon(burger);
    
    cout << "[Step 1] Checking SauceAddon..." << endl;
    assert(burger_with_sauce->get_cost() == 120.0);
    assert(burger_with_sauce->get_name() == "Burger (with saus)");

    // (100 + 20) * 2.0 = 240.0
    MenuItem* double_everything = new DoublePortion(burger_with_sauce);
    
    cout << "[Step 2] Checking DoublePortion of SauceAddon..." << endl;
    assert(double_everything->get_cost() == 240.0);
    
    string final_name = double_everything->get_name();
    assert(final_name.find("Double") != string::npos);
    assert(final_name.find("(with saus)") != string::npos);

    cout << "[Step 3] Checking Ingredients Scaling..." << endl;
    auto recipe = double_everything->get_resipt();
    
    if(recipe.count("Meat")) {
        assert(recipe["Meat"] == 0.4);
        cout << "  - Meat scaled correctly: 0.4" << endl;
    }

    delete double_everything; 

    cout << "=== [SUCCESS] All Decorator Assertions Passed! ===" << endl;
}

// 5. ТЕСТИ СКЛАДУ (INVENTORY)
void inventory_tests() {
    cout << "\n=== [TEST] Inventory (Custom Dictionary) started ===" << endl;
    
    Inventory<ProductKey, double> inv;
    
    ProductKey p1("Tomato", 1);
    ProductKey p2("Meat", 2);

    // Put & Get
    inv.put(p1, 10.5);
    inv.put(p2, 5.0);
    assert(inv.get_amount("Tomato") == 10.5);
    assert(inv.get_amount("Meat") == 5.0);

    // Update
    inv.put(p1, 20.0);
    assert(inv.get_amount("Tomato") == 20.0);

    // Remove
    inv.remove(p1);
    assert(inv.get_amount("Tomato") == 0);

    // Clear
    inv.clear_all();
    assert(inv.get_all().size() == 0);

    cout << "=== [OK] Inventory Dictionary tests passed ===" << endl;
}

// 6. ТЕСТИ БІЗНЕС-ЛОГІКИ (ЗАМОВЛЕННЯ ТА СПИСАННЯ)
void business_logic_tests() {
    cout << "\n=== [TEST] Business Logic (Order & Spend) started ===" << endl;

    RestaurantSystem rs;
    Inventory<ProductKey, double> inv;

    // Готуємо склад
    inv.put(ProductKey("Meat", 1), 2.0);
    inv.put(ProductKey("Bread", 2), 5.0);

    // Готуємо страву та рецепт
    MenuItem* burger = RestaurantResourceFactory::create_item("Dish", "Burger", 100, "FastFood");
    burger->add_ing("Meat", 0.5);
    burger->add_ing("Bread", 1.0);
    rs.add_menu_item(burger);

    // Тест 1: Успішне приготування
    bool result1 = rs.can_cook_and_spend(burger, inv);
    assert(result1 == true);
    assert(inv.get_amount("Meat") == 1.5);  
    assert(inv.get_amount("Bread") == 4.0);

    // Тест 2: Нестача продуктів
    inv.put(ProductKey("Meat", 1), 0.5);
    burger->add_ing("Tomato", 1.0); 
    bool result2 = rs.can_cook_and_spend(burger, inv);
    assert(result2 == false); 
    assert(inv.get_amount("Bread") == 4.0); 

    // Видалення
    rs.delete_menu_item("Burger"); 

    cout << "=== [OK] Business Logic & Validator tests passed ===" << endl;
}

void staff_management_tests() {
    cout << "\n=== [TEST] Staff Management started ===" << endl;

    Staff* chef = StaffFactory::hire_an_employee("Cook", "China food", "Gordon Ramsay", 5000.0);
    
    assert(chef != nullptr);
    assert(chef->get_name() == "Gordon Ramsay");
    assert(chef->get_dish() == "China food");
    assert(chef->get_salary() == 5000.0);

    Staff* waiter = StaffFactory::hire_an_employee("Waiter", "Fast food", "SpongeBob", 1500.0);
    assert(waiter != nullptr);
    assert(waiter->get_name() == "SpongeBob");
    assert(waiter->get_dish() == "Fast food");
    assert(waiter->get_salary() == 1500.0);

    delete chef;
    delete waiter;

    cout << "=== [OK] Staff Management tests passed! ===" << endl;
}

void authentication_tests() {
    cout << "\n=== [TEST] User Authentication started ===" << endl;

    UserSystem us;

    User* user = UsersFactory::create_user("Customer", "Alice", "secret_pass");
    us.add_user(user);

    // 1. Успішний логін
    User* logged_in = us.log_in("Alice", "secret_pass");
    assert(logged_in != nullptr);
    assert(logged_in->name == "Alice");

    // 2. Неправильний пароль
    User* failed_login = us.log_in("Alice", "wrong_pass");
    assert(failed_login == nullptr);

    // 3. Неіснуючий користувач
    User* ghost_login = us.log_in("Ghost", "secret_pass");
    assert(ghost_login == nullptr);
    cout << "=== [OK] User Authentication tests passed! ===" << endl;
}

int main() {
    try {
        cout << "=======================================" << endl;
        cout << "      STARTING FULL SYSTEM TESTS       " << endl;
        cout << "=======================================" << endl;

        utils_tests();
        factory_and_strategy_tests();
        decorator_tests();
        inventory_tests();
        business_logic_tests();
        staff_management_tests();
        authentication_tests();

        cout << "\n=======================================" << endl;
        cout << "|| ALL TEST MODULES PASSED SUCCESSFULLY! ||" << endl;
        cout << "=======================================" << endl;
        
    } catch (const exception& e) {
        cerr << "\n[CRITICAL ERROR] Test failed with exception: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}