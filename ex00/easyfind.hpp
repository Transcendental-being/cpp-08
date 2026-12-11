#ifndef EASYFIND_HPP
# define EASYFIND_HPP

# include <exception>

class	NotFoundException : public std::exception
{
public:
	NotFoundException();
	NotFoundException(const NotFoundException &other);
	NotFoundException	&operator=(const NotFoundException &other);
	virtual ~NotFoundException() throw();

	virtual const char	*what() const throw();
};

template <typename T>
typename T::iterator		easyfind(T &container, int value);

template <typename T>
typename T::const_iterator	easyfind(const T &container, int value);

# include "easyfind.tpp"

#endif
