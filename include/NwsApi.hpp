#ifndef NWSAPI_HPP
#define NWSAPI_HPP

#include<vector>
#include<string>
#include "ApiRequest.hpp"
#include "DateTime.hpp"

struct Location{
    std::string name;
    double latitude;
    double longitude;
};

struct ForecastNode{
    int number;
    std::string name;
    int temperature;
    int precipitationProbability;
    std::string windSpeed;
    std::string windDirection;
    std::string shortForecast;
    std::string longForecast;
};

struct HourlyForecastNode{
    DateTime startTime;
    DateTime endTime;
    int temperature;
    char temperatureUnit;
    int humidity;
    float dewpoint;
    char dewpointUnit;
    int precipitationProb;
    std::string windSpeed;
    std::string windDirection;
    std::string shortForecast;
};

class NwsApi {
    public:
        /**Sets the location for the NWS Api 
         * by setting the geographic coordinates in decimal
         * form. 
         *
         * @param coordinates A struct containing the latitude and longitude
         */
        void setLocation(const Location& coordinates);

        /**Requests the grid from the NWS API.
         * @return gridStruct 
         */
        int getGrid();

        /**Requests the forecast from the NWS API
         */
        std::vector<ForecastNode> getForecast();
        
        /**
         * Requests the hourly forecast from the NWS API
         */
        std::vector<HourlyForecastNode> getHourlyForecast();

        std::string getLocationName();
        std::string getErrorMessage(int errorCode);

    private:
        ApiRequest curl;
        Location coordinates;
        std::string forecastURL;
        std::string hourlyForecastURL;
        DateTime parseTimestamp(std::string timestamp);

};



#endif
