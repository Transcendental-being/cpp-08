#ifndef SPAN_HPP
# define SPAN_HPP

# include <vector>
# include <iterator>
# include <exception>

class	Span
{
private:
	unsigned int		_capacity;
	std::vector<int>	_numbers;

public:
	Span();
	Span(unsigned int n);
	Span(const Span &other);
	Span	&operator=(const Span &other);
	~Span();

	void	addNumber(int number);
	template <typename InputIt>
	void	addNumbers(InputIt first, InputIt last);

	long	shortestSpan() const;
	long	longestSpan() const;

	unsigned int	size() const;
	unsigned int	capacity() const;

	class	SpanFullException : public std::exception
	{
	public:
		SpanFullException();
		SpanFullException(const SpanFullException &other);
		SpanFullException	&operator=(const SpanFullException &other);
		virtual ~SpanFullException() throw();

		virtual const char	*what() const throw();
	};

	class	NoSpanException : public std::exception
	{
	public:
		NoSpanException();
		NoSpanException(const NoSpanException &other);
		NoSpanException	&operator=(const NoSpanException &other);
		virtual ~NoSpanException() throw();

		virtual const char	*what() const throw();
	};
};

template <typename InputIt>
void	Span::addNumbers(InputIt first, InputIt last)
{
	typename std::iterator_traits<InputIt>::difference_type	count;

	count = std::distance(first, last);
	if (count < 0
		|| static_cast<unsigned long>(count) > this->_capacity - this->_numbers.size())
		throw Span::SpanFullException();
	this->_numbers.insert(this->_numbers.end(), first, last);
}

#endif
