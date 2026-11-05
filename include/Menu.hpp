#ifndef MENU_HPP
#define MENU_HPP

#include <vector>
#include <string>
#include "NwsApi.hpp"

class NCurses; 
class Menu; 

struct ItemPayload{
    Menu *parentMenu;
    void *data;
};

struct MenuItem {
    std::string name;
    std::string description;
    ItemPayload payload;
};

class Menu{
    protected:
        std::vector<MenuItem> items;
        NCurses& ncurses;
        std::string title;
        bool showMenu = true;
    
    public:
        Menu(NCurses& ncurses);
        virtual ~Menu() = default;
        virtual void action(void* payload) = 0;
        void display();
};

class LocationMenu : public Menu {
    public:
        LocationMenu(NwsApi& nwsApi, NCurses& ncurses);
        ~LocationMenu();
        void action(void *payload) override;
        NwsApi& getNwsApi();

    private:
        NwsApi& nwsApi;
};

class ProductMenu : public Menu {
    public:
        ProductMenu(NwsApi& nwsApi, NCurses& ncurses);
        ~ProductMenu();
        void action(void *payload) override;

    private:
        NwsApi& nwsApi;
};

enum class Product {
    Forecast,
    HourlyForecast,
};

#endif
