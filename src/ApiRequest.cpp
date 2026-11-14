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
        curl_easy_setopt(this->curl, CURLOPT_CONNECTTIMEOUT, 60L);
        curl_easy_setopt(this->curl, CURLOPT_TIMEOUT, 60L);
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

int ApiRequest::sendRequest(std::string url) {
    this->clearBuffer();
    this->setURL(url);
    CURLcode code;
    code = curl_easy_perform(this->curl);

    if(code == CURLE_OK){
        long httpCode = -1;
        CURLcode res;
        res = curl_easy_getinfo(this->curl, CURLINFO_RESPONSE_CODE, &httpCode);

        if(res == CURLE_OK && httpCode == 200){ //Everything ok
            return 0;
        } else if(res != 0) { //libcurl failed to get result
            return res;
        } else if (res == 0 && httpCode != 200){ //http failure
            return -httpCode;
        }

        return 0;
    } else {
        return code;
    }
}

void ApiRequest::appendBuffer(char *ptr, size_t len){
    this->buffer.append(ptr, len);
}

size_t ApiRequest::callback(char *ptr, size_t size, size_t nmemb, 
        void *userdata){
   
    ApiRequest *apiRequest = static_cast<ApiRequest *>(userdata);
    apiRequest->appendBuffer(ptr, size * nmemb);

    return nmemb * size;
}

std::string ApiRequest::getErrorMessage(int errorCode){
    if(errorCode > 0){
        return curl_easy_strerror(static_cast<CURLcode>(errorCode));
    } else { //place holder to prevent it from handling an error code
             //which is an http error. I will implement these later
        return "HTTP Error";
    }
}
