#ifndef API_REQUEST_H
#define API_REQUEST_H

#include<string>
#include<cstddef>
#include<curl/curl.h>

class ApiRequest{
    public:
        ApiRequest(); //constructor
        ~ApiRequest();//Destructor
        int sendRequest(std::string url);
        std::string getBuffer();
        std::string getErrorMessage(int errorCode);

    private:
        CURL* curl;
        std::string buffer;
        void appendBuffer(char *ptr, size_t len);
        void clearBuffer(); //clear previous request from the buffer
        void setURL(std::string url); // change URL
        static size_t callback(char *ptr, size_t size, size_t nmemb, 
                void *userdata); //callback for libcurl
};
#endif
