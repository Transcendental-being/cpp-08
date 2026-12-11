#include <iostream>
#include <string>
#include <list>
#include <vector>
#include <stack>
#include "MutantStack.hpp"

int	main(void)
{
	std::cout << "===== Subject test with MutantStack =====" << std::endl;
	{
		MutantStack<int>	mstack;

		mstack.push(5);
		mstack.push(17);
		std::cout << mstack.top() << std::endl;
		mstack.pop();
		std::cout << mstack.size() << std::endl;
		mstack.push(3);
		mstack.push(5);
		mstack.push(737);
		mstack.push(0);

		MutantStack<int>::iterator	it = mstack.begin();
		MutantStack<int>::iterator	ite = mstack.end();

		++it;
		--it;
		while (it != ite)
		{
			std::cout << *it << std::endl;
			++it;
		}
		std::stack<int>	s(mstack);
		std::cout << "copied into a std::stack, top = " << s.top()
			<< ", size = " << s.size() << std::endl;
	}

	std::cout << "\n===== Same test with std::list (same output expected) =====" << std::endl;
	{
		std::list<int>	lst;

		lst.push_back(5);
		lst.push_back(17);
		std::cout << lst.back() << std::endl;
		lst.pop_back();
		std::cout << lst.size() << std::endl;
		lst.push_back(3);
		lst.push_back(5);
		lst.push_back(737);
		lst.push_back(0);

		std::list<int>::iterator	it = lst.begin();
		std::list<int>::iterator	ite = lst.end();

		++it;
		--it;
		while (it != ite)
		{
			std::cout << *it << std::endl;
			++it;
		}
	}

	std::cout << "\n===== Reverse iteration, const iteration =====" << std::endl;
	{
		MutantStack<std::string>	words;

		words.push("first");
		words.push("second");
		words.push("third");
		std::cout << "reverse:";
		for (MutantStack<std::string>::reverse_iterator rit = words.rbegin(); rit != words.rend(); ++rit)
			std::cout << " " << *rit;
		std::cout << std::endl;

		const MutantStack<std::string>	&constWords = words;

		std::cout << "const  :";
		for (MutantStack<std::string>::const_iterator cit = constWords.begin(); cit != constWords.end(); ++cit)
			std::cout << " " << *cit;
		std::cout << std::endl;
	}

	std::cout << "\n===== Copy, assignment, and another underlying container =====" << std::endl;
	{
		MutantStack<int>	original;

		original.push(1);
		original.push(2);

		MutantStack<int>	copy(original);
		MutantStack<int>	assigned;

		assigned = original;
		copy.push(3);
		std::cout << "original size " << original.size()
			<< ", copy size " << copy.size()
			<< ", assigned size " << assigned.size() << std::endl;

		MutantStack<int, std::vector<int> >	onVector;

		onVector.push(10);
		onVector.push(20);
		std::cout << "MutantStack on std::vector:";
		for (MutantStack<int, std::vector<int> >::iterator it = onVector.begin(); it != onVector.end(); ++it)
			std::cout << " " << *it;
		std::cout << std::endl;
	}
	return (0);
}
