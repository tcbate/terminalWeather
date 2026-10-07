#include <string>
#include <iostream>
#include <nlohmann/json.hpp>
#include "NwsApi.hpp"
#include "ApiRequest.hpp"

using json = nlohmann::json;

void NwsApi::setLocation(const Location& coordinates){
    this->coordinates = coordinates;
}

void NwsApi::getGrid() {
    std::string url = "https://api.weather.gov/points/";
    url += std::to_string(coordinates.latitude);
    url += ",";
    url += std::to_string(coordinates.longitude); 

    this->curl.sendRequest(url);
    json grid = json::parse(curl.getBuffer());

    this->forecastURL = grid["properties"]["forecast"];
    this->hourlyForecastURL = grid["properties"]["forecastHourly"];
}

std::vector<ForecastNode> NwsApi::getForecast(){
    this->curl.sendRequest(this->forecastURL);
    json forecast = json::parse(this->curl.getBuffer());
    
    std::vector<ForecastNode> forecastVector;

    int i = 0;
    while(i <= forecast["properties"]["periods"].size()-1){
        auto period = forecast["properties"]["periods"][i];
        ForecastNode node;
        node.number = period["number"].get<int>();
        node.name = period["name"];
        node.temperature = period["temperature"].get<int>();
        node.precipitationProbability = 
            period["probabilityOfPrecipitation"]["value"].get<int>();
        node.windSpeed = period["windSpeed"];
        node.windDirection = period["windDirection"];
        node.shortForecast = period["shortForecast"];
        node.longForecast = period["detailedForecast"];

        forecastVector.push_back(node);
        i++;
    }

    return forecastVector;
    
}

