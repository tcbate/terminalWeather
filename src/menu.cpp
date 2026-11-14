//menu.cpp
//Code which handles menus on the UI

#include <iostream>
#include <vector>
#include <string>
#include <fstream> 
#include <nlohmann/json.hpp>
#include "curses.hpp"
#include "NwsApi.hpp"
#include "Menu.hpp"
#include "ForecastDisplay.hpp"

using json = nlohmann::json;

Menu::Menu(NCurses& ncurses) : ncurses(ncurses)
{
}

void LocationMenu::action(void* passedLocation){
    if(!passedLocation){
        showMenu = false;
    } else {
    ForecastDisplay forecastDisplay(ncurses, nwsApi);
    Location *location = static_cast<Location *>(passedLocation);
    nwsApi.setLocation(*location);
    int res = nwsApi.getGrid();
    if(res != 0){
        std::string error = nwsApi.getErrorMessage(res);
        ncurses.showError(error);
    } else {
        ProductMenu productMenu(nwsApi, ncurses);
        productMenu.display();
    }
    }
}    

LocationMenu::LocationMenu(NwsApi& nwsApi, NCurses& ncurses) : Menu(ncurses), nwsApi(nwsApi){

    this->title = "Main Menu";

    std::ifstream file("locations.json");
    if(!file){
        std::cerr<< "File not found, or something";
    }

    json locations;
    file >> locations;

    for(auto entry : locations){
        Location *thisLocation = new Location;
        thisLocation->name = entry["name"].get<std::string>();
        thisLocation->latitude = entry["latitude"].get<double>();
        thisLocation->longitude = entry["longitude"].get<double>(); 

        MenuItem item;
        item.name = thisLocation->name;
        item.description = entry["description"].get<std::string>();
        
        ItemPayload payload;
        payload.parentMenu = this;
        payload.data = thisLocation;

        item.payload = payload;
        items.push_back(item);
    }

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

LocationMenu::~LocationMenu(){
    for(MenuItem item : items){
        delete((Location*)item.payload.data);
    }
}

void Menu::display(){
    while(showMenu)
    ncurses.displayMenu(this->items,this->title);
}

//ProductMenu
ProductMenu::ProductMenu(NwsApi& nwsApi, NCurses& ncurses) : Menu(ncurses), nwsApi(nwsApi){
    this->title = nwsApi.getLocationName();

    MenuItem item1;

    Product *product1 = new Product(Product::Forecast);

    item1.name = "Forecast";
    item1.description = " ";

    ItemPayload payload1;
    payload1.parentMenu = this;
    payload1.data = product1;

    item1.payload = payload1;

// Hourly Forecast
 
    MenuItem item2; 

    Product *product2 = new Product(Product::HourlyForecast);
    item2.name = "Hourly Forecast";
    item2.description = " ";

    ItemPayload payload2;
    payload2.parentMenu = this;
    payload2.data = product2;
    item2.payload = payload2;

    items.push_back(item2);

    items.push_back(item1);

//navigation buttons here
    MenuItem itemBack;
    itemBack.name = "Back";
    itemBack.description = " ";

    ItemPayload payloadBack;
    payloadBack.parentMenu = this;
    payloadBack.data = NULL;

    itemBack.payload = payloadBack;
    items.push_back(itemBack);
}

ProductMenu::~ProductMenu(){
    for(MenuItem item: items){
        delete((Product*)item.payload.data);
    }
}

void ProductMenu::action(void *data){
    if(!data){
        showMenu=false;
    } else {
    Product *productType = (Product *)data;
    
    switch(*productType) {
        case Product::Forecast:{
            std::vector<ForecastNode> forecast = nwsApi.getForecast();
            ForecastDisplay forecastDisplay(ncurses, nwsApi);
            forecastDisplay.displayForecast(forecast);
            break;}

        case Product::HourlyForecast:{
            std::vector<HourlyForecastNode> forecast = nwsApi.getHourlyForecast();
            ForecastDisplay forecastDisplay(ncurses,nwsApi);
            forecastDisplay.displayHourlyForecast(forecast);
            break;}
    } 
    }

}
