//ForecastDisplay.cpp
//Les fonctions pour afficher des forecasts qui utilise ma bibliothèque de 
//ncurses. 

#include<vector>
#include<string>
#include<sstream>
#include<iomanip>
#include"curses.hpp"
#include"NwsApi.hpp"
#include"ForecastDisplay.hpp"

ForecastDisplay::ForecastDisplay(NCurses& ncurses, NwsApi& nws)
    : display(ncurses), nwsApi(nws)
{
}


ForecastDisplay::~ForecastDisplay() {
    //in case it is needed
} 

void ForecastDisplay::displayForecast(std::vector<ForecastNode> forecast){
    std::string forecastText = "The forecast for : ";
    forecastText += nwsApi.getLocationName();
    forecastText += " \n\n";

    //later can be added the name of the place...
    for(ForecastNode& forecastDay: forecast){
        forecastText+=forecastDay.name;
        forecastText+="\n";
        forecastText+=forecastDay.longForecast;
        forecastText+="\n\n";
    }
    display.printText(forecastText,0,0);
}

void ForecastDisplay::displayHourlyForecast(std::vector<HourlyForecastNode> forecast){
    if(forecast.empty()){
        display.printText("Unable to display Forecast", 2,2);
    } else {

    std::ostringstream output;
    output << "Hourly Forecast for " << nwsApi.getLocationName() << "\n\n";

    for(HourlyForecastNode& node: forecast){
        output << node.startTime.getYear() << "-" << node.startTime.getMonth();
        output<< "-" << node.startTime.getDay() << " "<< node.startTime.getHour();
        output << ":"<<std::setw(2)
            << std::setfill('0')
            <<node.startTime.getMinute();

        output << " Temperature:"<<node.temperature << " ";
        output << "Humidity:"<<node.humidity<<"% ";
        output << "Precipitation:"<<node.precipitationProb<<"% ";
        output <<"Wind:"<<node.windDirection << " " <<node.windSpeed;


        output << "\n\n";
    }

    display.printText(output.str(),0,0);
    }
}
