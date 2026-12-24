#include <iostream>
#include "Span.hpp"
#include <list>
#include <ctime>
#include <cstdlib>

int main()
{
	srand(time(NULL));
	std::list<int> numbers;
	for (int i = 0; i < 1000; i++){
		numbers.push_back(rand());
	}

	Span sp = Span(1000);
	try {
		sp.addRange(numbers.begin(), numbers.end());
		std::cout << sp.shortestSpan() << std::endl;
		std::cout << sp.longestSpan() << std::endl;
	}catch (const std::exception& e){
		std::cout << e.what() << std::endl;
	}
	return 0;
}