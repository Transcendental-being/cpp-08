#include <algorithm>
#include <functional>
#include "Span.hpp"

Span::Span() : _capacity(0), _numbers()
{
	return ;
}

Span::Span(unsigned int n) : _capacity(n), _numbers()
{
	this->_numbers.reserve(n);
}

Span::Span(const Span &other) : _capacity(other._capacity), _numbers(other._numbers)
{
	return ;
}

Span	&Span::operator=(const Span &other)
{
	if (this != &other)
	{
		this->_capacity = other._capacity;
		this->_numbers = other._numbers;
	}
	return (*this);
}

Span::~Span()
{
	return ;
}

void	Span::addNumber(int number)
{
	if (this->_numbers.size() >= this->_capacity)
		throw Span::SpanFullException();
	this->_numbers.push_back(number);
}

long	Span::shortestSpan() const
{
	if (this->_numbers.size() < 2)
		throw Span::NoSpanException();

	std::vector<int>	sorted(this->_numbers);
	std::vector<long>	spans(sorted.size() - 1);

	std::sort(sorted.begin(), sorted.end());
	std::transform(sorted.begin() + 1, sorted.end(), sorted.begin(),
		spans.begin(), std::minus<long>());
	return (*std::min_element(spans.begin(), spans.end()));
}

long	Span::longestSpan() const
{
	if (this->_numbers.size() < 2)
		throw Span::NoSpanException();
	return (static_cast<long>(*std::max_element(this->_numbers.begin(), this->_numbers.end()))
		- *std::min_element(this->_numbers.begin(), this->_numbers.end()));
}

unsigned int	Span::size() const
{
	return (this->_numbers.size());
}

unsigned int	Span::capacity() const
{
	return (this->_capacity);
}

Span::SpanFullException::SpanFullException() : std::exception()
{
	return ;
}

Span::SpanFullException::SpanFullException(const SpanFullException &other) : std::exception(other)
{
	return ;
}

Span::SpanFullException	&Span::SpanFullException::operator=(const SpanFullException &other)
{
	if (this != &other)
		std::exception::operator=(other);
	return (*this);
}

Span::SpanFullException::~SpanFullException() throw()
{
	return ;
}

const char	*Span::SpanFullException::what() const throw()
{
	return ("Span is full: cannot add more numbers");
}

Span::NoSpanException::NoSpanException() : std::exception()
{
	return ;
}

Span::NoSpanException::NoSpanException(const NoSpanException &other) : std::exception(other)
{
	return ;
}

Span::NoSpanException	&Span::NoSpanException::operator=(const NoSpanException &other)
{
	if (this != &other)
		std::exception::operator=(other);
	return (*this);
}

Span::NoSpanException::~NoSpanException() throw()
{
	return ;
}

const char	*Span::NoSpanException::what() const throw()
{
	return ("Span needs at least two numbers to compute a span");
}
