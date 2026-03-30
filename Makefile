
# -------------------------------     HEAD     ------------------------------- #
# -------------------------------   preamble   ------------------------------- #
NAME		= ft_ping
DIR_BUILD	= .build/

RM_FLAGS	= -rf
RM			= rm $(RM_FLAGS)

AR_FLAGS	= -crs
AR			= ar $(AR_FLAGS)

MKDIR		= mkdir -p $(shell dirname $@)
ECHO		= echo

GCC_GDBF	= -g3
GCC_FLAGS	= -Wall -Werror -Wextra
GCC			= gcc $(GCC_FLAGS) $(GCC_GDBF)

# -------------------------------    source    ------------------------------- #
include src.mk

# -------------------------------    colors    ------------------------------- #
COLOR_GREEN	= \033[0;32m
COLOR_WHITE	= \033[0m

# -------------------------------   message   ------------------------------- #
MSG_OK		= $(COLOR_GREEN)[OK]$(COLOR_WHITE)
MSG_RULE	= $(ECHO) "$(MSG_OK) $(NAME) => Rule: $@"
MSG_OBJECT	= $(ECHO) "$(basename $(notdir $@))"
MSG_OBJECTS	= $(ECHO) "$(MSG_OK) compilation object"

# ----------------------------------  obj  ---------------------------------- #
OBJ		= $(addprefix $(DIR_BUILD), $(addsuffix .o, $(SRCS)))

# -------------------------------    RULES    ------------------------------- #
# -------------------------------     all     ------------------------------- #
.DEFAULT_GOAL	:= all
.PHONY	: all
all		: $(NAME)

# -------------------------------   ft_ping   ------------------------------- #
$(NAME)	: $(NAME_LIB)

$(NAME_LIB) : $(OBJ)
	@$(MSG_OBJECTS)
	$(AR) $(NAME_LIB) $(OBJ)
	@$(MSG_RULE)


# -------------------------------    object    ------------------------------- #
$(DIR_BUILD)%.o : $(DIR_SRC)%.s
	@$(MKDIR)
	$(ASM) $< -o $@

# -------------------------------    clean    ------------------------------- #
.PHONY	: clean
clean	:
	@$(RM) $(DIR_BUILD)
	@$(MSG_RULE)

# -------------------------------    fclean    ------------------------------- #
.PHONY	: fclean
fclean	: clean
	@$(RM) $(NAME_LIB)
	@$(MSG_RULE)

# -------------------------------      re      ------------------------------- #
.PHONY	: re
re		: fclean all
	@$(MSG_RULE)
