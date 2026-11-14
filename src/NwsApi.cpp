#include <string>
#include <iostream>
#include <nlohmann/json.hpp>
#include <limits>
#include "NwsApi.hpp"
#include "ApiRequest.hpp"

using json = nlohmann::json;

void NwsApi::setLocation(const Location& coordinates){
    this->coordinates = coordinates;
}

int NwsApi::getGrid() {
    std::string url = "https://api.weather.gov/points/";
    url += std::to_string(coordinates.latitude);
    url += ",";
    url += std::to_string(coordinates.longitude); 
    int curlRes;
    curlRes = this->curl.sendRequest(url);
    if(curlRes != 0) {
        return curlRes;
    }
    json grid = json::parse(curl.getBuffer());

    this->forecastURL = grid["properties"]["forecast"];
    this->hourlyForecastURL = grid["properties"]["forecastHourly"];

    return 0;
}

std::vector<ForecastNode> NwsApi::getForecast(){
    int res;
    res = this->curl.sendRequest(this->forecastURL);
    if(res != 0){
        return {};
    }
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

std::vector<HourlyForecastNode> NwsApi::getHourlyForecast(){
    int res;
    res = this->curl.sendRequest(this->hourlyForecastURL);
    if(res != 0){
        return {};
    }
    json forecast = json::parse(this->curl.getBuffer());

    std::vector<HourlyForecastNode> hourlyForecast;

    int i = 0;
    while( i < forecast["properties"]["periods"].size()){
        
        auto jsonNode = forecast["properties"]["periods"][i];
        HourlyForecastNode node;
        
        DateTime start;
        start.parse(jsonNode["startTime"]);
        node.startTime = start;
        
        DateTime end;
        end.parse(jsonNode["endTime"]);
        node.endTime = end;

        node.temperature = jsonNode["temperature"].get<int>();
        node.temperatureUnit = jsonNode["temperatureUnit"].get<std::string>()[0];

        auto probPrecip = jsonNode["probabilityOfPrecipitation"]["value"];
        if(!probPrecip.is_null()){
            node.precipitationProb = probPrecip.get<int>();
        } else {
            node.precipitationProb = 0;
        }

        auto relativeHumidity = jsonNode["relativeHumidity"]["value"];
        if(!relativeHumidity.is_null()){
            node.humidity = relativeHumidity.get<int>();
        } else {
            node.humidity = -1;
        }
        
        auto dewpointValue = jsonNode["dewpoint"]["value"];
        if(!dewpointValue.is_null()){
            node.dewpoint = dewpointValue.get<float>();
        } else {
            node.dewpoint = std::numeric_limits<float>::quiet_NaN();
        }
        //(for now... but this is bad and I need a parser for this)
        node.dewpointUnit = 'C';
        node.windSpeed = jsonNode["windSpeed"];
        node.windDirection = jsonNode["windDirection"];
        node.shortForecast = jsonNode["shortForecast"];

        hourlyForecast.push_back(node);
        i++;
    }

    return hourlyForecast;

}

std::string NwsApi::getLocationName(){
    return coordinates.name;
}

std::string NwsApi::getErrorMessage(int errorCode){
    return this->curl.getErrorMessage(errorCode);
}
