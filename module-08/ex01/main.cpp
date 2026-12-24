#include <iostream>
#include "Span.hpp"
#include <list>
#include <cstdlib>

int main()
{
	srand(time(NULL));
	std::vector<int> numbers(10000);
	for (int i = 0; i < 10000; i++){
		numbers.push_back(rand());
	}

	Span sp = Span(10000);
	try {
		sp.addRange(numbers.begin(), numbers.end());
		std::cout << sp.shortestSpan() << std::endl;
		std::cout << sp.longestSpan() << std::endl;
	}catch (const std::exception& e){
		std::cout << e.what() << std::endl;
	}
	
	return 0;
}