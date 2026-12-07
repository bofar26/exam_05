/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bigint.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mipang <mipang@student.42.fr>              #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-11-25 21:08:44 by mipang            #+#    #+#             */
/*   Updated: 2026-11-25 21:08:44 by mipang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bigint.hpp"
#include <algorithm>
#include <stdexcept>

std::size_t	bigint::boundlimit(std::size_t limit) const
{
	std::size_t	count = 0;
	for (std::size_t i = 0; i < digits.size(); i ++)
	{
		std::size_t digit = digits[i] - '0';
		if (count > limit / 10 || (count == limit / 10 && digit > limit % 10))
			return (limit);
		count = count * 10 + digit;
	}
	return (count);
}

bigint::bigint():digits("0"){}
bigint::bigint(std::size_t value)
{
	do{
		digits += static_cast<char>(value % 10 + '0');
		value /= 10;
	} while (value != 0);
	std::reverse(digits.begin(), digits.end());
}

bigint::bigint(const bigint& other):digits(other.digits){}
bigint::~bigint(){}
bigint	bigint::operator+(const bigint& other) const
{
	bigint	result;
	result.digits.clear();
	std::size_t i = digits.size();
	std::size_t	j = other.digits.size();
	int carry = 0;
	while (i > 0 || j > 0 || carry != 0)
	{
		int sum = carry;
		if (i > 0)
			sum += digits[--i] - '0';
		if (j > 0)
			sum += other.digits[--j] - '0';
		result.digits += static_cast<char>(sum % 10 + '0');
		carry = sum / 10;
	}
	std::reverse(result.digits.begin(), result.digits.end());
	return (result);
}

bigint&	bigint::operator++()
{
	*this = *this + 1;
	return (*this);
}

bigint	bigint::operator++(int)
{
	bigint	old(*this);

	++ *this;
	return (old);
}

bigint&	bigint::operator=(const bigint& other)
{
	digits = other.digits;
	return (*this);
}

bigint&	bigint::operator+=(const bigint& other)
{
	*this = *this + other;
	return (*this);
}

bigint&	bigint::operator<<=(const bigint& count)
{
	if (digits == "0")
		return (*this);
	const std::size_t	available = digits.max_size() - digits.size();
	const std::size_t	n = count.boundlimit(available + 1);
	if (n > available)
		throw std::length_error("bigint: too large to shift.");
	digits.append(n, '0');
	return (*this);
}

bigint&	bigint::operator>>=(const bigint& count)
{
	const std::size_t	n = count.boundlimit(digits.size());
	if (n >= digits.size())
		digits = "0";
	else
		digits.erase(digits.size() - n);
	return (*this);
}

bigint	bigint::operator<<(const bigint& count) const
{
	bigint	result(*this);

	result <<= count;
	return (result);
}

bigint	bigint::operator>>(const bigint& count) const
{
	bigint	result(*this);

	result >>= count;
	return (result);
}

bool	bigint::operator<(const bigint& other) const
{
	if (digits.size() == other.digits.size())
		return (digits < other.digits);
	return (digits.size() < other.digits.size());
}

bool	bigint::operator>(const bigint& other) const
{
	return (other < *this);
}

bool	bigint::operator<=(const bigint& other) const
{
	return (!(*this > other));
}

bool	bigint::operator>=(const bigint& other) const
{
	return (!(*this < other));
}

bool	bigint::operator==(const bigint& other) const
{
	return (digits == other.digits);
}

bool	bigint::operator!=(const bigint& other) const
{
	return (digits != other.digits);
}

std::ostream& operator<<(std::ostream& os, const bigint& b)
{
	os << b.digits;
	return (os);
}
