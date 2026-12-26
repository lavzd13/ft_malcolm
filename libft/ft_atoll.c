/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoll.c                                          :+:      :+:    :+:  */
/*                                                    +:+ +:+         +:+     */
/*   By: jlomic <jlomic@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/08 10:41:13 by jlomic            #+#    #+#             */
/*   Updated: 2023/09/11 16:37:25 by jlomic           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static int	idemo_nis(int *p, const char *string)
{
	int	i;
	int	minus;

	i = 0;
	minus = 1;
	while ((string[i] >= 9 && string[i] <= 13) || string[i] == 32)
		++i;
	if (string[i] == '-' || string[i] == '+')
	{
		if (string[i] == '-')
			minus = -1;
		++i;
	}
	*p = i;
	return (minus);
}

long long	ft_atoll(const char *nptr)
{
	int			i;
	int			sign;
	long long	number;

	number = 0;
	sign = idemo_nis(&i, nptr);
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		number = (number * 10) - (nptr[i] - '0');
		++i;
	}
	if (sign == 1)
		return (-number);
	return (number);
}
/*
#include<stdio.h>
#include<stdlib.h>
int main()
{
	int proba;
	int moje;
	char arr[] = "	  \v2147483647ab567";

	proba = atoi(arr);
	moje = ft_atoll(arr);
	printf("String: %s\nInt atoi: %d\n", arr, proba);
	printf("String: %s\nInt mine: %d\n", arr, moje);
}
*/
