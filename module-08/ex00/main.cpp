#include "easyfind.hpp"
#include <vector>
#include <list>

int main()
{
	std::vector<int> dates;
	dates.push_back(1996);
	dates.push_back(1995);
	dates.push_back(1994);
	dates.push_back(2000);
	std::cout << "====== Test mutable vector ======" << std::endl;
	try
	{
		int date = *easyfind(dates, 1995);
		std::cout << "Choosen date is in the list : "
				<< date << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}

	try
	{
		int date = *easyfind(dates, 2030);
		std::cout << "Choosen date is in the list : "
				<< date << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}

	
	std::cout << std::endl
		<< "====== Test const vector ====== " << std::endl;

	const std::vector<int> c_dates(dates);
	try
	{
		int date = *easyfind(c_dates, 1996);
		std::cout << "Choosen date is in the list : "
				<< date << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}

	try
	{
		int date = *easyfind(c_dates, 2050);
		std::cout << "Choosen date is in the list : "
				<< date << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}


	std::cout << std::endl
		<< "====== Test list container ====== " << std::endl;
	std::list<int> ages ;
	ages.push_back(30);
	ages.push_back(25);
	ages.push_back(22);
	ages.push_back(18);
	try {
		int name = *easyfind(ages, 18);
		std::cout << "Choosen date is in the list : "
				<< name << std::endl;

	} catch (const std::exception &e){
		std::cout << e.what() << std::endl;
	}

	try {
		int name = *easyfind(ages, 10);
		std::cout << "Choosen date is in the list : "
				<< name << std::endl;

	} catch (const std::exception &e){
		std::cout << e.what() << std::endl;
	}
	return 0;
}