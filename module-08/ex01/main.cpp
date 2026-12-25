#include <iostream>
#include "Span.hpp"
#include <list>
#include <ctime>
#include <cstdlib>

int main()
{
	std::cout << "==== Testing normal numbers === " << std::endl;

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

		Span big = Span(10000);
		
		try {
			big.addRange(numbers.begin(), numbers.end());
			std::cout << big.shortestSpan() << std::endl;
			std::cout << big.longestSpan() << std::endl;
			Span sp = Span(2);
			
		}catch (const std::exception& e){
			std::cout << e.what() << std::endl;
		}
	}

	{
		std::cout << "==== Testing full span  === " << std::endl;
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