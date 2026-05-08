/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bzero.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbaumann <sbaumann@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/24 10:25:56 by fsan-vic          #+#    #+#             */
/*   Updated: 2024/11/04 21:59:47 by sbaumann         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_bzero(void *s, size_t n)
{
	char	*tmp;

	tmp = (char *)s;
	while (n > 0)
	{
		*tmp = 0;
		tmp++;
		n--;
	}
}

// #include <string.h>
// #include <stdio.h>

// int main(int argc, char *argv[])
// {
//     if (argc < 2)
//     {
//         printf("Usage: %s [Ajouter une chaîne]\n", argv[0]);
//         return 1;
//     }

//     // Convertissez l'argument en une chaîne valide
//     char *input = argv[1];

//     // Affichez la chaîne d'origine
//     printf("Chaîne d'origine : %s\n", input);

//     // Utilisez ft_bzero pour transformer la chaîne en une chaîne nulle
//     ft_bzero(input, ft_strlen(input));

//     // Affichez la chaîne transformée caractère par caractère
//     printf("Chaîne transformée : ");
//     for (int i = 0; input[i] != '\0'; i++)
//     {
//         printf("%d ", input[i]);
//     }
//     printf("\n");

//     return 0;
// }
