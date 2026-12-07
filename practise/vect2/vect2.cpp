/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vect2.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mipang <mipang@student.42.fr>              #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-11-25 22:06:04 by mipang            #+#    #+#             */
/*   Updated: 2026-11-25 22:06:04 by mipang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "vect2.hpp"

vect2::vect2():x(0),y(0){}
vect2::vect2(int x, int y):x(x),y(y){}
vect2::vect2(const vect2& other):x(other.x), y(other.y){}
vect2::~vect2(){}
vect2	vect2::operator+(const vect2& other) const
{
	vect2	result;
	result.x = x + other.x;
	result.y = y + other.y;
	return (result);
}

vect2	vect2::operator-(const vect2& other) const
{
	vect2	result;
	result.x = x - other.x;
	result.y = y - other.y;
	return (result);
}

vect2	vect2::operator-() const
{
	vect2	result;
	result.x = -x;
	result.y = -y;
	return (result);
}

vect2	vect2::operator*(int m) const
{
	vect2	result;
	result.x = x * m;
	result.y = y * m;
	return (result);
}

vect2&	vect2::operator++()
{
	x += 1;
	y += 1;
	return (*this);
}

vect2	vect2::operator++(int)
{
	vect2	old(*this);

	x ++;
	y ++;
	return (old);
}

vect2&	vect2::operator--()
{
	x -= 1;
	y -= 1;
	return (*this);
}

vect2	vect2::operator--(int)
{
	vect2	old(*this);

	x --;
	y --;
	return (old);
}

vect2&	vect2::operator+=(const vect2& other)
{
	x += other.x;
	y += other.y;
	return (*this);
}

vect2&	vect2::operator-=(const vect2& other)
{
	x -= other.x;
	y -= other.y;
	return (*this);
}

vect2&	vect2::operator*=(int m)
{
	x *= m;
	y *= m;
	return (*this);
}

int		vect2::operator[](int i) const
{
	if (i == 0)
		return (x);
	return (y);
}

int&	vect2::operator[](int i)
{
	if (i == 0)
		return (x);
	return (y);
}

bool	vect2::operator==(const vect2& other) const
{
	return ((x == other.x) && (y == other.y));
}

bool	vect2::operator!=(const vect2& other) const
{
	return ((x != other.x) || (y != other.y));
}

vect2	operator*(int i, const vect2& other)
{
	return(other * i);
}

std::ostream&	operator<<(std::ostream& os, const vect2& v)
{
	os << "{" << v[0] << ", " << v[1] << "}";
	return (os);
}
