NAME := minishell

LIBFT_DIR := libft
LIBFT := $(LIBFT_DIR)/libft.a

LDFLAGS := -L$(LIBFT_DIR)
LIBS := -lft -lreadline

CC := cc
CFLAGS := -Wall -Wextra -Werror
INCLUDES := -Iinclude -I$(LIBFT_DIR)/include

# If compiled on macOS, use brew readline instead of libedit
# TODO: try compilation on Linux
ifeq ($(shell uname),Darwin)
	READLINE_PREFIX := $(shell brew --prefix readline)
	INCLUDES += -I$(READLINE_PREFIX)/include
	LDFLAGS += -L$(READLINE_PREFIX)/lib
endif

ifdef OPTIMIZED
	CFLAGS += -O3
endif

ifdef DEBUG_OPTIMIZED
	CFLAGS += -O2 -g
endif

ifdef DEBUG
	CFLAGS += -O0 -g3 -fno-omit-frame-pointer
endif

ifdef SAN
	CFLAGS += -O0 -g3 -fno-omit-frame-pointer -fsanitize=address,undefined
endif

SRC_DIR := src
OBJ_DIR := obj
PARSING_TEST_DIR := parsing_test

# TODO: Update before submission
# SRC_FILES := $(notdir $(wildcard $(SRC_DIR)/*.c))
SRCS := $(shell find $(SRC_DIR) -type f -name '*.c')

OBJS := $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

DEPS := $(OBJS:%.o=%.d)

PARSING_TEST_SRCS :=	$(filter-out 	$(SRC_DIR)/main.c \
										$(SRC_DIR)/signals.c \
										$(SRC_DIR)/heredoc.c \
										$(SRC_DIR)/execute/% \
										$(SRC_DIR)/test_utils.c \
						, $(SRCS)) \
						$(wildcard $(PARSING_TEST_DIR)/*.c)

all: $(NAME)

bonus: all

$(NAME): $(LIBFT) $(OBJS)
	@echo "\x1b[1;32m[LINKING] Build $@ binary:\x1b[m"
	$(CC) $(CFLAGS) $(INCLUDES) $(OBJS) $(LDFLAGS) $(LIBS) -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -MMD -MP -c $< -o $@

$(LIBFT):
	@echo "\x1b[1;33mMake libft:\x1b[m"
	$(MAKE) -C $(LIBFT_DIR) --silent $(if $(OPTIMIZED),OPTIMIZED=1) $(if $(DEBUG_OPTIMIZED),DEBUG_OPTIMIZED=1) $(if $(DEBUG),DEBUG=1) $(if $(SAN),SAN=1)

opti:
	@echo "\x1b[1;7;36m-> [OPTIMIZED MODE] <-\x1b[m"
	$(MAKE) OPTIMIZED=1

debugopti:
	@echo "\x1b[1;7;36m-> [DEBUG OPTIMIZED MODE] <-\x1b[m"
	$(MAKE) DEBUG_OPTIMIZED=1

debug:
	@echo "\x1b[1;7;36m-> [DEBUG MODE] <-\x1b[m"
	$(MAKE) DEBUG=1

san:
	@echo "\x1b[1;7;36m-> [SANITIZE MODE] <-\x1b[m"
	$(MAKE) SAN=1

clean:
	@echo "\x1b[1;31mclean:\x1b[m"
	rm -rf $(OBJ_DIR)
	@echo "\x1b[1;33mclean libft:\x1b[m"
	$(MAKE) -C $(LIBFT_DIR) clean --silent

fclean: clean
	@echo "\x1b[1;31mfclean:\x1b[m"
	rm -rf $(NAME)
	@echo "\x1b[1;33mfclean libft:\x1b[m"
	$(MAKE) -C $(LIBFT_DIR) fclean --silent

re: fclean all

reopti: fclean opti

redebugopti: fclean debugopti

redebug: fclean debug

resan: fclean san

ptest: $(LIBFT) $(PARSING_TEST_SRCS)
	@echo "\x1b[1;7;36m[PARSING TEST] Test lexer and AST :\x1b[m"
	$(CC) $(CFLAGS) -g $(INCLUDES) $(PARSING_TEST_SRCS) $(LDFLAGS) $(LIBS) -o ptest

ptestclean:
	rm -rf ptest ptest.dSYM

reptest: ptestclean ptest

-include $(DEPS)

.PHONY:	all bonus opti debugopti debug san clean fclean re reopti redebugopti redebug resan ptest ptestclean reptest
