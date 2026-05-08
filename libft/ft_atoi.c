/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/27 15:18:02 by fsan-vic          #+#    #+#             */
/*   Updated: 2024/11/03 15:59:29 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	ft_atoi(const char *str)
{
	int		result;
	short	pos_or_neg;
	int		i;

	result = 0;
	pos_or_neg = 1;
	i = 0;
	while (str[i] == '\n' || str[i] == '\t' || str[i] == '\f'
		|| str[i] == '\r' || str[i] == '\v' || str[i] == ' ')
		i++;
	if ((str[i] == '+') || (str[i] == '-'))
	{
		if (str[i] == '-')
		{
			pos_or_neg = -1;
		}
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		result = result * 10 + (str[i] -48);
		i++;
	}
	return (pos_or_neg * result);
}

// int	main(void)
// {
// 	printf("Valeur en ASCII -89768987\n");
// 	int result = ft_atoi("-89768987");
// 	printf("Valeur en INT %d\n", result);
// }
