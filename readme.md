# Terminal Weather

An application which uses the NWS API to pull weather information for a
specific location, and displays text based products on the terminal.

## Why I made it

After having aborted a couple of camping trips due to incoming severe weather,
or suspected severe weather based on forecasts that I was finding, I realized
that was a good idea to write something which will go through the approprate
APIs and then gather all the severe weather information available through the
NWS and SPC in order to make it easier and more efficient to look up this
information and from there, design a plan of action. 

## Features

### Implemented features
1. 7 day forecast
2. Hourly Forecast

### Planned features
1. NWS Watches and Warnings
2. SPC Convective Outlooks
3. SPC Mesoscale Discussions

## How to use this program
This program reads the locations from a file called `locations.json` located
in the root. These locations will be presented on a menu to the user, allowing
the user to choose a location, and then view the forecasting (and alert)
products available for that location. Support will be added to add and remove
locations through an ncurses form, but at the moment, it needs to be done
through this json file. 

## Architecture
This C++ program is written to follow an approximation of MVC, however this
was not perfectly followed. The C libraries of `ncurses` and `libcurl` handle
the display of information and the gathering of information from the internet.
These libraries are encapsulated inside of C++ objects, accept and return
C++ objects such as `std::string` and `std::vector`. Inside the objects, they
convert the data to C conventions and call the C code as necessary. 

As this was designed to work with json already, nlohmann/json was used for both
parsing the API response and for parsing the locations.


## Building
This project is a cmake project. From the root directory create a directory
`build` and then change to this directory. 

After installing `libcurl` and `ncurses` as needed

1. `cmake ..`
2. `make`

and then to run:
`./TerminalWeather`


## Technologies used
1. C++
2. libcurl
3. ncurses
4. nlohmann/json
5. cmake
