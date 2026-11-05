#ifndef DATETIME_HPP
#define DATETIME_HPP

#include<string>

enum class DateTimeParserState{
    Year,
    Month,
    Day,
    Hour,
    Minute,
    Second
};

class DateTime{
    public:
        DateTime();
        /**
         * error -2 mis-aligned dashes
         * error -3 'T' not aligned
         * error -4 already assigned
         */
        int parse(std::string timestamp);
        //getters (no setters)
        int getYear();
        int getMonth();
        int getDay();
        int getHour();
        int getMinute();
        int getSecond();
        int getTimezone();
    private:
        int year;
        int month;
        int day;
        int hour;
        int minute;
        int second;
        int timezoneHour;
        int timezoneMinute;
        bool timezonePositive;
        bool assigned;
};

#endif 
