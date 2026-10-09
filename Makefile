
# -------------------------------     HEAD     ------------------------------- #
# -------------------------------   preamble   ------------------------------- #
NAME		= ft_ping

DIR_BUILD	= .build/
DIR_INC		= include/

RM_FLAGS	= -rf
RM			= rm $(RM_FLAGS)

AR_FLAGS	= -crs
AR			= ar $(AR_FLAGS)

MKDIR		= mkdir -p $(dir $@)
ECHO		= echo

GCC_GDBF	= -g3
GCC_INCF	= -I $(DIR_INC)
GCC_DEPF	= -MMD -MP
GCC_ERRF	= -Wall -Werror -Wextra
GCC			= gcc $(GCC_ERRF) $(GCC_DEPF) $(GCC_INCF) $(GCC_GDBF)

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

# -------------------------------  obj & dep  ------------------------------- #
OBJ		= $(addprefix $(DIR_BUILD), $(addsuffix .o, $(SRCS)))
DEP		= $(OBJ:.o=.d)

-include $(DEP)

# -------------------------------    RULES    ------------------------------- #
# -------------------------------     all     ------------------------------- #
.DEFAULT_GOAL	:= all
.PHONY	: all
all		: $(NAME)

# -------------------------------   ft_ping   ------------------------------- #
$(NAME)	: $(OBJ)
	@$(MSG_OBJECTS)
	$(GCC) $^ -o $@ $(LIBS)
	@$(MSG_RULE)


# -------------------------------    object    ------------------------------- #
$(DIR_BUILD)%.o : $(DIR_SRC)%.c
	@$(MKDIR)
	$(GCC) -c $< -o $@

# -------------------------------    clean    ------------------------------- #
.PHONY	: clean
clean	:
	@$(RM) $(DIR_BUILD)
	@$(MSG_RULE)

# -------------------------------    fclean    ------------------------------- #
.PHONY	: fclean
fclean	: clean
	@$(RM) $(NAME)
	@$(MSG_RULE)

# -------------------------------      re      ------------------------------- #
.PHONY	: re
re		: fclean all
	@$(MSG_RULE)
