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

RED := \033[31m
GREEN := \033[32m
YELLOW := \033[33m
REV_BBLUE := \033[1;7;36m
RESET_COLOR := \033[0m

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
	@echo "${GREEN}[LINKING] Build $@ binary:${RESET_COLOR}"
	$(CC) $(CFLAGS) $(INCLUDES) $(OBJS) $(LDFLAGS) $(LIBS) -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -MMD -MP -c $< -o $@

$(OBJ_DIR):
	@echo "${GREEN}Create $@ directory:${RESET_COLOR}"
	mkdir -p $@
	@echo "${GREEN}[COMPILATION]${RESET_COLOR}"

$(LIBFT):
	@echo "${YELLOW}Make libft:${RESET_COLOR}"
	$(MAKE) -C $(LIBFT_DIR) --silent $(if $(OPTIMIZED),OPTIMIZED=1) $(if $(DEBUG_OPTIMIZED),DEBUG_OPTIMIZED=1) $(if $(DEBUG),DEBUG=1) $(if $(SAN),SAN=1)
opti:
	@echo "${REV_BBLUE}-> [OPTIMIZED MODE] <-${RESET_COLOR}"
	$(MAKE) OPTIMIZED=1

debug_opti:
	@echo "${REV_BBLUE}-> [DEBUG OPTIMIZED MODE] <-${RESET_COLOR}"
	$(MAKE) DEBUG_OPTIMIZED=1

debug:
	@echo "${REV_BBLUE}-> [DEBUG MODE] <-${RESET_COLOR}"
	$(MAKE) DEBUG=1

san:
	@echo "${REV_BBLUE}-> [SANITIZE MODE] <-${RESET_COLOR}"
	$(MAKE) SAN=1

clean:
	@echo "${RED}clean:${RESET_COLOR}"
	rm -rf $(OBJ_DIR)
	@echo "${YELLOW}clean libft:${RESET_COLOR}"
	$(MAKE) -C $(LIBFT_DIR) clean --silent

fclean: clean
	@echo "${RED}fclean:${RESET_COLOR}"
	rm -rf $(NAME)
	@echo "${YELLOW}fclean libft:${RESET_COLOR}"
	$(MAKE) -C $(LIBFT_DIR) fclean --silent

re: fclean all

reopti: fclean opti

redebug_opti: fclean debug_opti

redebug: fclean debug

resan: fclean san

test: $(LIBFT) $(TEST_SRCS)
	@echo "${REV_BBLUE}[TEST] Test lexer and AST :${RESET_COLOR}"
	$(CC) $(CFLAGS) $(INCLUDES) $(TEST_SRCS) $(LDFLAGS) $(LIBS) -o parsing_test

test_clean:
	rm -rf parsing_test parsing_test.dSYM

retest: test_clean test

-include $(DEPS)

.PHONY:	all opti debug_opti debug san clean fclean re reopti redebug_opti redebug resan test
