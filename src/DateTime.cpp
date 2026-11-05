//DateTime.cpp
//Date Time class which handles parsing of dates etc.

#include<string>
#include"DateTime.hpp"

DateTime::DateTime(){
    this->year = 0;
    this->month = 0;
    this->day = 0;
    this->hour = 0;
    this->minute = 0;
    this->second=0;
    this->timezoneHour = 0;
    this->timezoneMinute = 0;
    this->timezonePositive = false;
    this->assigned = false;
}

int DateTime::parse(std::string timestamp){
    if(this->assigned == true){
        return -4;
    }
    // in the format, II = Timezone hour, nn = timezone minute
    std::string format = "YYYY-MM-DDTHH:mm:ss+II:nn";
    //"2026-10-16T07:00:00-05:00"
    if(format.size() != timestamp.size()){
        return -1;
    }

    int i = 0;
    while(i < format.size()){
       if(format[i] == 'Y' && timestamp[i] >= '0' && timestamp[i] <= '9'){
        this->year = this->year * 10 + (timestamp[i]-'0');
       }
       else if(format[i] == 'M' && timestamp[i] >= '0' && timestamp[i] <= '9'){
           this->month = this->month * 10 + (timestamp[i] - '0');
        }
        else if(format[i] == 'D' && timestamp[i] >= '0' && timestamp[i] <= '9'){
            this->day = this->day * 10 + (timestamp[i] - '0');
       }
        else if(format[i] == 'H' && timestamp[i] >= '0' && timestamp[i] <= '9'){
            this->hour = this->hour * 10 + (timestamp[i] - '0');
        }
        else if(format[i] == 'm' && timestamp[i] >= '0' && timestamp[i] <= '9'){
            this->minute = this->minute * 10 + (timestamp[i] - '0');
        }
        else if(format[i] == 's' && timestamp[i] >= '0' && timestamp[i] <= '9'){
            this->second = this->second * 10 + (timestamp[i] - '0');
        }
         else if(format[i] == 'I' && timestamp[i] >= '0' && timestamp[i] <= '9'){
            this->timezoneHour = this->timezoneHour* 10 + (timestamp[i] - '0');
        }
         else if(format[i] == 'n' && timestamp[i] >= '0' && timestamp[i] <= '9'){
            this->timezoneMinute = this->timezoneMinute* 10 + (timestamp[i] - '0');
         
        }
        else if(format[i] == '-' && (timestamp[i] == '-')){
            i++;
            continue;
        }
        else if (format[i] == 'T' && (timestamp[i] == 'T')){
            i++;
            continue;
        }
       else if (format[i] == ':' && timestamp[i] == ':'){
           i++;
           continue;
       }
       else if(format[i] == '+' && timestamp[i] == '+'){
           timezonePositive = true;
       }
       else if(format[i] == '+' && timestamp[i] == '-'){
           timezonePositive = false;
       } else {
           return -1;
       }

       i++;
    }
    if(timezonePositive == false){
        timezoneHour = timezoneHour * -1;
    }
    this->assigned = true;
    return 0;
}

int DateTime::getYear(){
    return this->year;
}

int DateTime::getMonth(){
    return this->month;
}

int DateTime::getDay(){
    return this->day;
}

int DateTime::getHour(){
    return this->hour;
}

int DateTime::getMinute(){
    return this->minute;
}

int DateTime::getSecond(){
    return this->second;
}
