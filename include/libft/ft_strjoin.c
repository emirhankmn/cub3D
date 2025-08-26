/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eakman <eakman@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/15 13:58:38 by bdemirbu          #+#    #+#             */
/*   Updated: 2024/07/20 18:47:16 by eakman           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	lenght;
	char	*a;

	lenght = ft_strlen(s1) + ft_strlen(s2) + 1;
	a = (char *)malloc(sizeof(char) * (lenght));
	if (!a)
		return (0);
	ft_strlcpy(a, s1, lenght);
	ft_strlcat(a, s2, lenght);
	return (a);
}
