# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: zshkukan <zshkukan@student.42amman.com>    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/12/20 20:21:33 by zshkukan          #+#    #+#              #
#    Updated: 2025/12/20 20:30:52 by zshkukan         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc
CFLAGS = -Wall -Werror -Wextra

CLIENT = client
SERVER = server

B_CLIENT = client_bonus
B_SERVER = server_bonus


LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a


CLIENT_SRC = client.c
SERVER_SRC = server.c

B_CLIENT_SRC = client_bonus.c
B_SERVER_SRC = server_bonus.c


CLIENT_OBJ = $(CLIENT_SRC:.c=.o)
SERVER_OBJ = $(SERVER_SRC:.c=.o)

B_CLIENT_OBJ = $(B_CLIENT_SRC:.c=.o)
B_SERVER_OBJ = $(B_SERVER_SRC:.c=.o)


all: $(LIBFT) $(CLIENT) $(SERVER)


$(LIBFT):
	make -C $(LIBFT_DIR)

$(CLIENT): $(CLIENT_OBJ)
	$(CC) $(CFLAGS) $(CLIENT_OBJ) $(LIBFT) -o $(CLIENT)

$(SERVER): $(SERVER_OBJ)
	$(CC) $(CFLAGS) $(SERVER_OBJ) $(LIBFT) -o $(SERVER)


bonus: fclean $(LIBFT) $(B_CLIENT) $(B_SERVER)

$(B_CLIENT): $(B_CLIENT_OBJ)
	$(CC) $(CFLAGS) $(B_CLIENT_OBJ) $(LIBFT) -o $(B_CLIENT)

$(B_SERVER): $(B_SERVER_OBJ)
	$(CC) $(CFLAGS) $(B_SERVER_OBJ) $(LIBFT) -o $(B_SERVER)

clean:
	rm -f $(CLIENT_OBJ) $(SERVER_OBJ) $(B_CLIENT_OBJ) $(B_SERVER_OBJ)
	make -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(CLIENT) $(SERVER) $(B_CLIENT) $(B_SERVER)
	make -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re bonus
