#include <iostream>
#include <string>
#include <vector>
#include <curl/curl.h>
#include <pugixml.hpp>

using namespace std;

struct NewsItem {
    string title;
    string description;
    string link;
};

size_t WriteCallback(void* contents, size_t size, size_t nmemb, string* s) {
    s->append((char*)contents, size * nmemb);
    return size * nmemb;
}

vector<NewsItem> parse_rss(const string& xml_data) {
    vector<NewsItem> items;
    pugi::xml_document doc;
    pugi::xml_parse_result result = doc.load_string(xml_data.c_str());
    
    if (!result) return items;
    
    pugi::xml_node channel = doc.child("rss").child("channel");
    for (pugi::xml_node item : channel.children("item")) {
        NewsItem news;
        news.title = item.child("title").text().get();
        news.description = item.child("description").text().get();
        news.link = item.child("link").text().get();
        items.push_back(news);
    }
    return items;
}

string fetch_rss(const string& url) {
    CURL* curl = curl_easy_init();
    string data;
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &data);
        curl_easy_perform(curl);
        curl_easy_cleanup(curl);
    }
    return data;
}

int main() {
    cout << "Парсер українських новин (RSS)\n";
    cout << "Доступні джерела:\n";
    cout << "1. Укрінформ\n2. BBC Україна\n3. Радіо Свобода\n";
    
    int choice;
    cout << "Виберіть (1-3): ";
    cin >> choice;
    
    string url;
    switch(choice) {
        case 1: url = "https://www.ukrinform.ua/rss"; break;
        case 2: url = "https://www.bbc.com/ukrainian/topics/c404v5n7pdkt/rss.xml"; break;
        case 3: url = "https://www.radiosvoboda.org/api/z-q-p-e"; break;
        default: cout << "Невірний вибір.\n"; return 1;
    }
    
    cout << "Завантаження...\n";
    string xml = fetch_rss(url);
    if (xml.empty()) {
        cout << "Не вдалося завантажити.\n";
        return 1;
    }
    
    auto news = parse_rss(xml);
    cout << "\nОстанні новини:\n";
    cout << string(50, '=') << "\n";
    for (size_t i = 0; i < min(news.size(), size_t(5)); ++i++) {
        cout << i+1 << ". " << news[i].title << "\n";
        cout << "   " << news[i].description.substr(0, 100) << "...\n\n";
    }
    
    return 0;
}
