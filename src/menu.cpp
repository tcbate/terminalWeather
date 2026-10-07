//menu.cpp
//Code which handles menus on the UI

#include <vector>
#include <string>
#include "curses.hpp"
#include "NwsApi.hpp"
#include "Menu.hpp"
#include "ForecastDisplay.hpp"

Menu::Menu(NCurses& ncurses) : ncurses(ncurses)
{
}

void LocationMenu::action(void* passedLocation){
    if(!passedLocation){
        showMenu = false;
    } else {
    ForecastDisplay forecastDisplay(ncurses);
    Location *location = static_cast<Location *>(passedLocation);
    nwsApi.setLocation(*location);
    nwsApi.getGrid();

    ProductMenu productMenu(nwsApi, ncurses);
    productMenu.display();
    }
}    

LocationMenu::LocationMenu(NwsApi& nwsApi, NCurses& ncurses) : Menu(ncurses), nwsApi(nwsApi){
    //Location 1
    Location *location1 = new Location;

    location1->name = "Pike Lake State Park";
    location1->latitude = 43.316192683790035;
    location1->longitude =  -88.30740556449213;

    MenuItem item1;
    item1.name = "Pike Lake State Park";
    item1.description = " ";

    ItemPayload payload1;
    payload1.parentMenu = this;
    payload1.data = location1;

    item1.payload = payload1;

    items.push_back(item1);

    //Location 2
    Location *location2 = new Location;
    
    location2->name = "Bigfoot Beach State Park";
    location2->latitude = 42.57206035027246;
    location2->longitude = -88.4257686348783;

    MenuItem item2;
    item2.name = "Bigfoot Beach State Park";
    item2.description = " ";

    ItemPayload payload2;
    payload2.parentMenu = this;
    payload2.data = location2;

    item2.payload = payload2;

    items.push_back(item2);

    //quit
    MenuItem quit;
    quit.name = "Quit";
    quit.description = " ";

    ItemPayload payloadQuit;
    payloadQuit.parentMenu = this;
    payloadQuit.data= NULL;

    quit.payload = payloadQuit;
    items.push_back(quit);
    
} 

void Menu::display(){
    while(showMenu)
    ncurses.displayMenu(this->items);
}

//ProductMenu
ProductMenu::ProductMenu(NwsApi& nwsApi, NCurses& ncurses) : Menu(ncurses), nwsApi(nwsApi){

    MenuItem item1;

    Product *product1 = new Product(Product::Forecast);

    item1.name = "Forecast";
    item1.description = " ";

    ItemPayload payload1;
    payload1.parentMenu = this;
    payload1.data = product1;

    item1.payload = payload1;

    items.push_back(item1);

    MenuItem itemBack;
    itemBack.name = "Back";
    itemBack.description = " ";

    ItemPayload payloadBack;
    payloadBack.parentMenu = this;
    payloadBack.data = NULL;

    itemBack.payload = payloadBack;
    items.push_back(itemBack);
}

void ProductMenu::action(void *data){
    if(!data){
        showMenu=false;
    } else {
    Product *productType = (Product *)data;
    
    switch(*productType) {
        case Product::Forecast:
            std::vector<ForecastNode> forecast = nwsApi.getForecast();
            ForecastDisplay forecastDisplay(ncurses);
            forecastDisplay.displayForecast(forecast);
            break;
    } 
    }

}
