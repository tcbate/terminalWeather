//ApiRequest.cpp
//Class which governs the requests to and from the NWS API

#include<iostream>
#include<curl/curl.h>
#include "ApiRequest.hpp"

ApiRequest::ApiRequest() {
   this->curl = curl_easy_init();
   if(this->curl){
       
       // Set the user agent as requested by the NWS API
        curl_easy_setopt(this->curl,CURLOPT_USERAGENT,
               "CampingTerminalWeather (tcbate@icloud.com)");

        curl_easy_setopt(this->curl, 
                CURLOPT_WRITEFUNCTION, 
                &ApiRequest::callback);

        curl_easy_setopt(this->curl, CURLOPT_WRITEDATA,
                this);

        curl_easy_setopt(this->curl, CURLOPT_FOLLOWLOCATION,1L);
   }

}

ApiRequest::~ApiRequest() {
   curl_easy_cleanup(this->curl); 
}

void ApiRequest::clearBuffer() {
    this->buffer.clear();
}

std::string ApiRequest::getBuffer() {
    return this->buffer;
}

void ApiRequest::setURL(std::string url) {
    //faire quelque chose
    curl_easy_setopt(this->curl,
            CURLOPT_URL,
            url.c_str());
}

void ApiRequest::sendRequest(std::string url) {
    this->clearBuffer();
    this->setURL(url);
    curl_easy_perform(this->curl);
}


void ApiRequest::appendBuffer(char *ptr, size_t len){
    this->buffer.append(ptr, len);
}

size_t ApiRequest::callback(char *ptr, size_t size, size_t nmemb, 
        void *userdata){
   
    ApiRequest *apiRequest = static_cast<ApiRequest *>(userdata);
    apiRequest->appendBuffer(ptr, size * nmemb);

    return nmemb * size;
    //faire quelque chose
}

               

    
