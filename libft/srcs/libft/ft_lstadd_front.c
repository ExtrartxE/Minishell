/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_front.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/15 14:04:28 by ncapellu          #+#    #+#             */
/*   Updated: 2025/03/06 13:16:52 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/libft.h"

void	ft_lstadd_front(t_list **lst, t_list *new)
{
	if (!lst || !new)
		return ;
	new->next = *lst;
	*lst = new;
}

/*
#include <stdio.h>

int main(void)
{

    t_list *head;
    t_list *new_node1; 
    t_list *new_node2; 

    new_node1 = ft_lstnew("Second node");
    head = new_node1;

    new_node2 = ft_lstnew("First node");

    ft_lstadd_front(&head, new_node2);

    printf("Contenu du premier nœud : %s\n", (char *)head->content);
    printf("Contenu du deuxième nœud : %s\n", (char *)head->next->content);

    free(new_node1);
    free(new_node2);
    return (0);
}
*/