#include <iostream>
#include <algorithm>
#include <map>


int main() {

    std::map<std::string, int> ages;
    ages["Mohamed"] = 30;
    ages["Said"] = 320;

    for (std::map<std::string, int>::iterator it = ages.begin(); it != ages.end(); ++it){
        std::cout << "Key : " << it->first ;
        std::cout << "Value : " << it->second << std::endl;
    }

    return 0;
}