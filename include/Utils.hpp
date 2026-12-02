#ifndef UTILS_HPP
#define UTILS_HPP

#include <iostream>
#include <string>
#include <stdexcept>
#include<numeric>

using namespace std;

class Discountable {
    public:
        static double apply_discount(int price, int percent) {
            double tot_price = price * (1.0 - percent / 100.0);
            return  tot_price > 0 ? tot_price : 0;
        }
};

class Message{
    private:
    Message(){}
    public:
    static void info(const string msg){
            cout<<"[INFO]: "<<msg<<endl;
        }
        static void error(const string msg){
            cout<<"[ERROR]: "<<msg<<endl;
        }
};
class Validator {
public:
    static string clean(string input) {
        if (input.find('\'') != string::npos || 
            input.find('\"') != string::npos || 
            input.find(';') != string::npos) {
            throw runtime_error("Apostrophe, quotes or semicolon are not allowed!");
        }
        return input;
    }

    static bool is_input_safe(string input) {
        try {
            clean(input);
            return true; 
        } catch (const runtime_error& e) {
            Message::error(e.what());
            Message::info("Please, try again without special characters.");
            return false; 
        }
    }
    static int get_safe_int() {
        int value;
        while (true) {
            if (!(cin >> value)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                Message::error("Invalid input! Please enter a number.");
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
            return value;
        }
    }
};

#endif