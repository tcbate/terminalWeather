#include <iostream>
#include "ApiRequest.hpp"

int main() {
    ApiRequest request;

    request.sendRequest("https://api.weather.gov/alerts?active=true&limit=500");
    std::cout << request.getBuffer();
    return 0;
}

