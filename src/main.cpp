#include <iostream>
#include <vector>
#include "ApiRequest.hpp"
#include "NwsApi.hpp"
int main() {
    NwsApi nws;
    Coordinates coords;
    coords.latitude = 43.316192683790035;
    coords.longitude =  -88.30740556449213;

    nws.setLocation(coords);
    nws.getGrid();
    std::vector<ForecastNode> forecast = nws.getForecast();
    std::cout<<forecast[0].name;

    return 0;
}

