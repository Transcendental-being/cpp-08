#include <iostream>
#include <vector>
#include <list>
#include <climits>
#include <cstdlib>
#include <ctime>
#include "Span.hpp"

static void	printSpans(const Span &sp)
{
	std::cout << "size " << sp.size() << "/" << sp.capacity();
	try
	{
		long	shortest = sp.shortestSpan();
		long	longest = sp.longestSpan();

		std::cout << " | shortest: " << shortest << " | longest: " << longest << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << " | exception: " << e.what() << std::endl;
	}
}

int	main(void)
{
	std::srand(static_cast<unsigned int>(std::time(NULL)));

	std::cout << "===== Subject test =====" << std::endl;
	{
		Span	sp = Span(5);

		sp.addNumber(6);
		sp.addNumber(3);
		sp.addNumber(17);
		sp.addNumber(9);
		sp.addNumber(11);
		std::cout << sp.shortestSpan() << std::endl;
		std::cout << sp.longestSpan() << std::endl;
	}

	std::cout << "\n===== Not enough numbers / span full =====" << std::endl;
	{
		Span	sp(2);

		printSpans(sp);
		sp.addNumber(42);
		printSpans(sp);
		sp.addNumber(42);
		printSpans(sp);
		try
		{
			sp.addNumber(1);
		}
		catch (std::exception &e)
		{
			std::cout << "exception: " << e.what() << std::endl;
		}
	}

	std::cout << "\n===== Negative numbers and extreme values =====" << std::endl;
	{
		Span	sp(4);

		sp.addNumber(-10);
		sp.addNumber(10);
		sp.addNumber(INT_MIN);
		sp.addNumber(INT_MAX);
		printSpans(sp);
	}

	std::cout << "\n===== addNumbers with a range of iterators =====" << std::endl;
	{
		std::vector<int>	source;
		std::list<int>		more;
		Span				sp(10);

		for (int i = 0; i < 6; ++i)
			source.push_back(i * 100);
		more.push_back(7);
		more.push_back(1000);
		sp.addNumbers(source.begin(), source.end());
		sp.addNumbers(more.begin(), more.end());
		printSpans(sp);
		try
		{
			sp.addNumbers(source.begin(), source.end());
		}
		catch (std::exception &e)
		{
			std::cout << "exception: " << e.what() << std::endl;
		}
		printSpans(sp);
	}

	std::cout << "\n===== 10 000 then 100 000 random numbers =====" << std::endl;
	{
		std::vector<int>	big;

		for (int i = 0; i < 100000; ++i)
			big.push_back(std::rand() - RAND_MAX / 2);

		Span	tenThousand(10000);
		Span	hundredThousand(100000);

		tenThousand.addNumbers(big.begin(), big.begin() + 10000);
		hundredThousand.addNumbers(big.begin(), big.end());
		printSpans(tenThousand);
		printSpans(hundredThousand);
	}

	std::cout << "\n===== Copy and assignment =====" << std::endl;
	{
		Span	original(3);

		original.addNumber(1);
		original.addNumber(5);

		Span	copy(original);
		Span	assigned;

		assigned = original;
		copy.addNumber(100);
		printSpans(original);
		printSpans(copy);
		printSpans(assigned);
	}
	return (0);
}
