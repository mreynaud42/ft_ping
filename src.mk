
# -------------------------------    source    ------------------------------- #

DIR_SRC	= src/
SRC		= ft_ping parsing_ping findopt host_to_ipv4 send_echo recv_echo \
	print_ping stats handler_signal icmp_info print_icmp error

SRCS	= $(SRC)

LIBM_FLAG	= -lm

LIBS	= $(LIBM_FLAG)