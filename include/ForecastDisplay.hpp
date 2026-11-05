//ForecastDisplay.hpp
//Les fonctions pour afficher des forecasts qui utilise ma bibliothèque de 
//ncurses. 
#ifndef FORECASTDISPLAY_HPP
#define FORECASTDISPLAY_HPP

#include<vector>
#include<string>
#include"curses.hpp"
#include"NwsApi.hpp"

class ForecastDisplay {
    public: 
        ForecastDisplay(NCurses& ncurses, NwsApi& nws);
        ~ForecastDisplay();
        void displayForecast(std::vector<ForecastNode> forecast);
        void displayHourlyForecast(std::vector<HourlyForecastNode> forecast);

    private:
        NCurses& display;      
        NwsApi& nwsApi;

};
#endif
