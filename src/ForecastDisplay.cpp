//ForecastDisplay.cpp
//Les fonctions pour afficher des forecasts qui utilise ma bibliothèque de 
//ncurses. 

#include<vector>
#include<string>
#include"curses.hpp"
#include"NwsApi.hpp"
#include"ForecastDisplay.hpp"

ForecastDisplay::ForecastDisplay(NCurses& ncurses)
    : display(ncurses)
{
}


ForecastDisplay::~ForecastDisplay() {
    //in case it is needed
} 

void ForecastDisplay::displayForecast(std::vector<ForecastNode> forecast){
    std::string forecastText = "The forecast for : \n\n";
    //later can be added the name of the place...
    for(ForecastNode& forecastDay: forecast){
        forecastText+=forecastDay.name;
        forecastText+="\n";
        forecastText+=forecastDay.longForecast;
        forecastText+="\n\n";
    }
    display.printText(forecastText,0,0);
}

