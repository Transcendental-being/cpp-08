#include <iostream>
#include <vector>
#include <list>
#include <deque>
#include "easyfind.hpp"

template <typename T>
static void	search(T &container, int value)
{
	try
	{
		typename T::iterator	it = easyfind(container, value);

		std::cout << "found " << value << " at position "
			<< std::distance(container.begin(), it) << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "searching " << value << ": " << e.what() << std::endl;
	}
}

int	main(void)
{
	std::cout << "===== std::vector =====" << std::endl;
	{
		std::vector<int>	vec;

		for (int i = 0; i < 10; ++i)
			vec.push_back(i * 10);
		search(vec, 0);
		search(vec, 50);
		search(vec, 90);
		search(vec, 42);
	}

	std::cout << "\n===== std::list (duplicates: first occurrence) =====" << std::endl;
	{
		std::list<int>	lst;

		lst.push_back(7);
		lst.push_back(3);
		lst.push_back(7);
		lst.push_back(-1);
		search(lst, 7);
		search(lst, -1);
		search(lst, 8);
	}

	std::cout << "\n===== std::deque, modifying through the iterator =====" << std::endl;
	{
		std::deque<int>	deq(3, 5);

		*easyfind(deq, 5) = 42;
		for (size_t i = 0; i < deq.size(); ++i)
			std::cout << deq[i] << " ";
		std::cout << std::endl;
	}

	std::cout << "\n===== const container and empty container =====" << std::endl;
	{
		const std::vector<int>	constVec(4, 1);
		std::vector<int>		empty;

		std::cout << "const: *easyfind = " << *easyfind(constVec, 1) << std::endl;
		search(empty, 1);
	}
	return (0);
}
