#include<iostream>
#include"include/json.hpp"
#include"include/di.hpp"
#include"include/sqlite-amalgamation-3510300/sqlite3.h"
#include "include/Utils.hpp"
#include "include/Models.hpp"
#include "include/Systems.hpp"
#include "include/Storage.hpp"
#include "include/Controler.hpp"
#include<vector>
#include<fstream>
#include<string>
#include<random>        
#include<cstdlib>
#include <stdexcept>      
#include<algorithm>
#include<climits>
#include <pqxx/pqxx>
#include<ctime>

// Почитати про клауд
// Патерни

using json = nlohmann::json;
using namespace std;
namespace di = boost::di;

class App {
private:
    MenuController controller; 

public:
    App(IStorage& storage, RestaurantSystem& rs, UserSystem& us, Inventory<ProductKey, double>& inv)
        : controller(rs, us, inv, storage) {}

    void run() {
        controller.load_data(); 
        controller.run_main_loop();       
        controller.save_data();
    }
};


#ifndef TESTING

int main() {
    const char* db_url = std::getenv("DATABASE_URL");

    if (db_url == nullptr || *db_url == '\0') {
        throw std::runtime_error("DATABASE_URL is not set");
    }

    std::string connection_str(db_url);

    try {
        auto storage = std::make_shared<PostgresStorage>(connection_str);

        const auto injector = di::make_injector(
            di::bind<IStorage>().to(storage),                        
            di::bind<RestaurantSystem>().in(di::singleton),
            di::bind<UserSystem>().in(di::singleton),
            di::bind<Inventory<ProductKey, double>>().in(di::singleton)
        );

        App app = injector.create<App>();

        app.run();

    } catch (const std::exception& e) {
        Message::error("CRITICAL ERROR: " + string(e.what()));
        return 1;
    }

    return 0;
}

#endif
