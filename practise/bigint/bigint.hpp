/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bigint.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mipang <mipang@student.42.fr>              #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-11-25 21:03:12 by mipang            #+#    #+#             */
/*   Updated: 2026-11-25 21:03:12 by mipang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BIGINT_HPP
#define BIGINT_HPP

#include <string>

class bigint{
	private:
		std::string	digits;
		std::size_t	boundlimit(std::size_t limit) const;
	public:
		bigint();
		bigint(std::size_t value);
		bigint(const bigint& other);
		~bigint();
		bigint	operator+(const bigint& other) const;
		bigint&	operator++();
		bigint	operator++(int);
		bigint&	operator=(const bigint& other);
		bigint&	operator+=(const bigint& other);
		bigint&	operator<<=(const bigint& count);
		bigint&	operator>>=(const bigint& count);
		bigint	operator<<(const bigint& count) const;
		bigint	operator>>(const bigint& count) const;
		bool	operator<(const bigint& other) const;
		bool	operator>(const bigint& other) const;
		bool	operator<=(const bigint& other) const;
		bool	operator>=(const bigint& other) const;
		bool	operator==(const bigint& other) const;
		bool	operator!=(const bigint& other) const;
		friend	std::ostream& operator<<(std::ostream& os, const bigint& b);
};

#endif
