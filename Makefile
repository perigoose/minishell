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
TEST_DIR := test

# TODO: Update before submission
SRC_FILES := $(notdir $(wildcard $(SRC_DIR)/*.c))

SRCS := $(addprefix $(SRC_DIR)/, $(SRC_FILES))

OBJS := $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

DEPS := $(OBJS:%.o=%.d)

TEST_SRCS := $(filter-out $(SRC_DIR)/main.c $(SRC_DIR)/execute_%.c, $(SRCS)) $(wildcard $(TEST_DIR)/*.c)

all: $(NAME)

$(NAME): $(LIBFT) $(OBJS)
	@echo "\033[32m[LINKING] Build $@ binary:\033[m"
	$(CC) $(CFLAGS) $(INCLUDES) $(OBJS) $(LDFLAGS) $(LIBS) -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -MMD -MP -c $< -o $@

$(OBJ_DIR):
	@echo "\033[32mCreate $@ directory:\033[m"
	mkdir -p $@
	@echo "\033[32m[COMPILATION]\033[m"

$(LIBFT):
	@echo "\033[33mMake libft:\033[m"
	$(MAKE) -C $(LIBFT_DIR) --silent $(if $(OPTIMIZED),OPTIMIZED=1) $(if $(DEBUG_OPTIMIZED),DEBUG_OPTIMIZED=1) $(if $(DEBUG),DEBUG=1) $(if $(SAN),SAN=1)
opti:
	@echo "\033[1;7;36m-> [OPTIMIZED MODE] <-\033[m"
	$(MAKE) OPTIMIZED=1

debug_opti:
	@echo "\033[1;7;36m-> [DEBUG OPTIMIZED MODE] <-\033[m"
	$(MAKE) DEBUG_OPTIMIZED=1

debug:
	@echo "\033[1;7;36m-> [DEBUG MODE] <-\033[m"
	$(MAKE) DEBUG=1

san:
	@echo "\033[1;7;36m-> [SANITIZE MODE] <-\033[m"
	$(MAKE) SAN=1

clean:
	@echo "\033[31mclean:\033[m"
	rm -rf $(OBJ_DIR)
	@echo "\033[33mclean libft:\033[m"
	$(MAKE) -C $(LIBFT_DIR) clean --silent

fclean: clean
	@echo "\033[31mfclean:\033[m"
	rm -rf $(NAME)
	@echo "\033[33mfclean libft:\033[m"
	$(MAKE) -C $(LIBFT_DIR) fclean --silent

re: fclean all

reopti: fclean opti

redebug_opti: fclean debug_opti

redebug: fclean debug

resan: fclean san

test: $(LIBFT) $(TEST_SRCS)
	@echo "\033[1;7;36m[TEST] Test lexer and AST :\033[m"
	$(CC) $(CFLAGS) $(INCLUDES) $(TEST_SRCS) $(LDFLAGS) $(LIBS) -o parsing_test

test_clean:
	rm -rf parsing_test parsing_test.dSYM

retest: test_clean test

-include $(DEPS)

.PHONY:	all opti debug_opti debug san clean fclean re reopti redebug_opti redebug resan test
