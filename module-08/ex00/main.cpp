#include "easyfind.hpp"
#include <vector>

int main() {
    std::vector<int> v;
    v.push_back(1);    
    v.push_back(2);    
    v.push_back(3);
    try {
        std::cout << *easyfind(v, 132) << std::endl;
    }catch(const std::exception& e){
        std::cout << e.what() << std::endl;
    }
    return 0;
}