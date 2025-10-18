// curl.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <curl/curl.h>
#include <string>
#include <fstream>
using namespace std;

size_t write_callback(void* contents, size_t size, size_t num, string* userp) {
	size_t totalsize = size * num;
	userp->append((char*)contents, totalsize);

	return totalsize;

}

int main()
{
	curl_global_init(CURL_GLOBAL_DEFAULT);
	CURL* curl;
	curl = curl_easy_init();
	if (!curl) {
		cout << "failed";
	}
	else {

		cout << "Connection with the server established!"<<endl;
		curl_easy_setopt(curl, CURLOPT_URL,
			"https://generativelanguage.googleapis.com/v1beta/models/gemini-2.5-pro:generateContent");
		curl_easy_setopt(curl, CURLOPT_POST, 1L);

		while (true) {
			string q;
			cout << "ask a question:";
			getline(cin, q);
			string det = R"({
    "contents": [
        {
            "parts": [
                {
                    "text": ")" + q + R"("
                }
            ]
        }
    ]
})";
			curl_easy_setopt(curl, CURLOPT_POSTFIELDS, det.c_str());
			struct curl_slist* headers = NULL;
			string Response;
			headers = curl_slist_append(headers, "Content-Type: application/json");
			headers = curl_slist_append(headers,
				"X-goog-api-key: AIzaSyC288yaAXFafYB9YzgcsVy5I0BstdVg60A");
			curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
			curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
			curl_easy_setopt(curl, CURLOPT_WRITEDATA, &Response);
			CURLcode res = curl_easy_perform(curl);

			if (res == CURLE_OK) {
				cout << res << endl;
				cout << Response;
			}
			else { cout << "failure"; }
		}

			curl_easy_cleanup(curl);
		




	}
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
