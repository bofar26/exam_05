/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bsq.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mipang <mipang@student.42.fr>              #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-07 13:36:53 by mipang            #+#    #+#             */
/*   Updated: 2026-12-07 13:36:53 by mipang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BSQ_H
#define BSQ_H

#define _POSIX_C_SOURCE_ 200809L
#include <stdlib.h>
#include <stdio.h>
#include <limits.h>

typedef struct{
	int rows;
	int cols;
	char empty, obs, full;
	char **grid;
} Map;

#endif
