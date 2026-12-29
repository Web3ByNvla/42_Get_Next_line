/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gunovell <gunovell@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 09:35:32 by gunovell          #+#    #+#             */
/*   Updated: 2026/12/29 09:35:35 by gunovell         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stddef.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

char	*ft_strjoin(char *s1, char *s2);
char	*ft_strchr(char *s, int c);
char	*process_line(char **stash);
void	*ft_memcpy(void *dest, const void *src, size_t count);
size_t	ft_strlen(char *str);
char	*get_next_line(int fd);
char	*liberate_stash(char *stash, int len);
int		pos_char(char *str, char searched);
char	*make_it_free(char **ptr1, char **ptr2);

#endif
