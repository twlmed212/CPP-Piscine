#include <iostream>
#include "Span.hpp"
#include <list>
#include <ctime>
#include <cstdlib>

int main()
{
	Span sp = Span(5);
	sp.addNumber(6);
	sp.addNumber(3);
	sp.addNumber(17);
	sp.addNumber(9);
	sp.addNumber(11);
	std::cout << sp.shortestSpan() << std::endl;
	std::cout << sp.longestSpan() << std::endl;


	{
		std::cout << "==== Testing random numbers === " << std::endl;
		srand(time(NULL));
		std::list<int> numbers;
		for (int i = 0; i < 10000; i++){
			numbers.push_back(rand());
		}

		Span sp = Span(2);
		try {
			sp.addNumber(2);
			sp.addNumber(2);
			sp.addNumber(2);
			std::cout << sp.shortestSpan() << std::endl;
			std::cout << sp.longestSpan() << std::endl;
		}catch (const std::exception& e){
			std::cout << e.what() << std::endl;
		}
	}

	return 0;
}