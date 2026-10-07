#include <iostream>
#include <vector>
#include "ApiRequest.hpp"
#include "NwsApi.hpp"
#include "curses.hpp"
#include "ForecastDisplay.hpp"

int main() {
    NwsApi nws;
    NCurses ncurses;

    LocationMenu locationMenu(nws, ncurses);
    locationMenu.display();

    return 0;
}

