#include "easyfind.hpp"

NotFoundException::NotFoundException() : std::exception()
{
	return ;
}

NotFoundException::NotFoundException(const NotFoundException &other) : std::exception(other)
{
	return ;
}

NotFoundException	&NotFoundException::operator=(const NotFoundException &other)
{
	if (this != &other)
		std::exception::operator=(other);
	return (*this);
}

NotFoundException::~NotFoundException() throw()
{
	return ;
}

const char	*NotFoundException::what() const throw()
{
	return ("easyfind: value not found in container");
}
