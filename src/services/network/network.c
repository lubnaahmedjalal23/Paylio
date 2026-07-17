#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <curl/curl.h>

#include "network.h"

static size_t writeCallback(
        void *contents,
        size_t size,
        size_t nmemb,
        void *userp)
{
    strcat((char *)userp, (char *)contents);

    return size * nmemb;
}

int networkConnect(void)
{
    printf("\nConnecting to Paylio Cloud...\n");

    curl_global_init(CURL_GLOBAL_DEFAULT);

    return 1;
}

void networkDisconnect(void)
{
    curl_global_cleanup();

    printf("Disconnected.\n");
}

int networkVerifyMerchant(
        const char *merchantUPI,
        char *response)
{
    CURL *curl;

    char url[256];

    response[0] = '\0';

    sprintf(
        url,
        "http://127.0.0.1:8000/api/merchant/%s",
        merchantUPI
    );

    curl = curl_easy_init();

    if(curl == NULL)
        return 0;

    curl_easy_setopt(curl, CURLOPT_URL, url);

    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);

    curl_easy_setopt(curl, CURLOPT_WRITEDATA, response);

    CURLcode result = curl_easy_perform(curl);

    curl_easy_cleanup(curl);

    return result == CURLE_OK;
}


    int networkSendPayment(
    const char *senderUPI,
    const char *merchantUPI,
    float amount,
    const char *provider,
    const char *deviceToken,
    const char *sessionToken,
    const char *signature,
    char *response
)
    

{
    CURL *curl;

    struct curl_slist *headers = NULL;

    char json[512];

    response[0] = '\0';

    sprintf(
    json,

    "{"

    "\"sender_upi\":\"%s\","

    "\"merchant_upi\":\"%s\","

    "\"amount\":%.2f,"

    "\"provider\":\"%s\","

    "\"device_token\":\"%s\","

    "\"session_token\":\"%s\","

    "\"signature\":\"%s\""

    "}",

    senderUPI,

    merchantUPI,

    amount,

    provider,

    deviceToken,

    sessionToken,

    signature
);

    curl = curl_easy_init();

    if(curl == NULL)
        return 0;

    headers = curl_slist_append(
        headers,
        "Content-Type: application/json"
    );

    curl_easy_setopt(
        curl,
        CURLOPT_URL,
        "http://127.0.0.1:8000/api/payment"
    );

    curl_easy_setopt(
        curl,
        CURLOPT_HTTPHEADER,
        headers
    );

    curl_easy_setopt(
        curl,
        CURLOPT_POSTFIELDS,
        json
    );

    curl_easy_setopt(
        curl,
        CURLOPT_WRITEFUNCTION,
        writeCallback
    );

    curl_easy_setopt(
        curl,
        CURLOPT_WRITEDATA,
        response
    );

    CURLcode result =
        curl_easy_perform(curl);

    curl_easy_cleanup(curl);

    curl_slist_free_all(headers);

    return result == CURLE_OK;
}

  int networkRegister(

    const char *name,

    const char *upi,

    const char *fingerprint,

    const char *language,

    const char *provider,

    const char *deviceToken,

    const char *deviceSecret,

    char *response
)
{

    CURL *curl;

    struct curl_slist *headers=NULL;

    char json[1024];

    response[0]='\0';

    sprintf(

        json,

        "{"

        "\"name\":\"%s\","

        "\"upi\":\"%s\","

        "\"fingerprint\":\"%s\","

        "\"language\":\"%s\","

        "\"provider\":\"%s\","

        "\"device_token\":\"%s\","

        "\"device_secret\":\"%s\""

        "}",

        name,

        upi,

        fingerprint,

        language,

        provider,

        deviceToken,
        
        deviceSecret

    );

    curl=curl_easy_init();

    if(curl==NULL)
        return 0;

    headers=curl_slist_append(

        headers,

        "Content-Type: application/json"

    );

    curl_easy_setopt(

        curl,

        CURLOPT_URL,

        "http://127.0.0.1:8000/api/register"

    );

    curl_easy_setopt(

        curl,

        CURLOPT_HTTPHEADER,

        headers

    );

    curl_easy_setopt(

        curl,

        CURLOPT_POSTFIELDS,

        json

    );

    curl_easy_setopt(

        curl,

        CURLOPT_WRITEFUNCTION,

        writeCallback

    );

    curl_easy_setopt(

        curl,

        CURLOPT_WRITEDATA,

        response

    );

    CURLcode result=curl_easy_perform(curl);

    curl_easy_cleanup(curl);

    curl_slist_free_all(headers);

    return result==CURLE_OK;

}

int networkStartSession(
    const char *sessionToken,
    const char *userUPI,
    const char *deviceToken,
    char *response
)
{
    CURL *curl;
    struct curl_slist *headers = NULL;

    char json[512];

    response[0] = '\0';

    sprintf(
        json,
        "{"
        "\"session_token\":\"%s\","
        "\"user_upi\":\"%s\","
        "\"device_token\":\"%s\""
        "}",
        sessionToken,
        userUPI,
        deviceToken
    );

    curl = curl_easy_init();

    if(curl == NULL)
        return 0;

    headers = curl_slist_append(
        headers,
        "Content-Type: application/json"
    );

    curl_easy_setopt(curl,
        CURLOPT_URL,
        "http://127.0.0.1:8000/api/session/start");

    curl_easy_setopt(curl,
        CURLOPT_HTTPHEADER,
        headers);

    curl_easy_setopt(curl,
        CURLOPT_POSTFIELDS,
        json);

    curl_easy_setopt(curl,
        CURLOPT_WRITEFUNCTION,
        writeCallback);

    curl_easy_setopt(curl,
        CURLOPT_WRITEDATA,
        response);

    CURLcode result = curl_easy_perform(curl);

    curl_easy_cleanup(curl);
    curl_slist_free_all(headers);

    return result == CURLE_OK;
}

int networkRefreshSession(
    const char *sessionToken,
    char *response
)
{
    CURL *curl;
    struct curl_slist *headers = NULL;

    char json[256];

    response[0] = '\0';

    sprintf(
        json,
        "{"
        "\"session_token\":\"%s\""
        "}",
        sessionToken
    );

    curl = curl_easy_init();

    if(curl == NULL)
        return 0;

    headers = curl_slist_append(
        headers,
        "Content-Type: application/json"
    );

    curl_easy_setopt(curl,
        CURLOPT_URL,
        "http://127.0.0.1:8000/api/session/refresh");

    curl_easy_setopt(curl,
        CURLOPT_HTTPHEADER,
        headers);

    curl_easy_setopt(curl,
        CURLOPT_POSTFIELDS,
        json);

    curl_easy_setopt(curl,
        CURLOPT_WRITEFUNCTION,
        writeCallback);

    curl_easy_setopt(curl,
        CURLOPT_WRITEDATA,
        response);

    CURLcode result = curl_easy_perform(curl);

    curl_easy_cleanup(curl);
    curl_slist_free_all(headers);

    return result == CURLE_OK;
}

int networkEndSession(
    const char *sessionToken,
    char *response
)
{
    CURL *curl;
    struct curl_slist *headers = NULL;

    char json[256];

    response[0] = '\0';

    sprintf(
        json,
        "{"
        "\"session_token\":\"%s\""
        "}",
        sessionToken
    );

    curl = curl_easy_init();

    if(curl == NULL)
        return 0;

    headers = curl_slist_append(
        headers,
        "Content-Type: application/json"
    );

    curl_easy_setopt(curl,
        CURLOPT_URL,
        "http://127.0.0.1:8000/api/session/end");

    curl_easy_setopt(curl,
        CURLOPT_HTTPHEADER,
        headers);

    curl_easy_setopt(curl,
        CURLOPT_POSTFIELDS,
        json);

    curl_easy_setopt(curl,
        CURLOPT_WRITEFUNCTION,
        writeCallback);

    curl_easy_setopt(curl,
        CURLOPT_WRITEDATA,
        response);

    CURLcode result = curl_easy_perform(curl);

    curl_easy_cleanup(curl);
    curl_slist_free_all(headers);

    return result == CURLE_OK;
}