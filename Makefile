NAME := minishell

LIBFT_DIR := libft
LIBFT := $(LIBFT_DIR)/libft.a

LDFLAGS := -L$(LIBFT_DIR)
LIBS := -lft -lreadline

CC := cc
CFLAGS := -Wall -Wextra -Werror
INCLUDES := -Iinclude -I$(LIBFT_DIR)/include

# If compiled on macOS, use brew readline instead of libedit
ifeq ($(shell uname),Darwin)
	READLINE_PREFIX := $(shell brew --prefix readline)
	INCLUDES += -I$(READLINE_PREFIX)/include
	LDFLAGS += -L$(READLINE_PREFIX)/lib
endif

ifdef DEBUG
	CFLAGS += -O0 -g3 -fno-omit-frame-pointer
endif

SRC_DIR := src
OBJ_DIR := obj

# TODO: Update before submission
SRCS := $(shell find $(SRC_DIR) -type f -name '*.c')
OBJS := $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
DEPS := $(OBJS:%.o=%.d)

TESTER_DIR := tester
TESTER_REPO := git@github.com:lucas-russier1/mish_tester

all: $(NAME)

bonus: all

$(NAME): $(LIBFT) $(OBJS)
	@printf "\033[1;32m[LINKING] Build %s binary\033[m\n" "$@"
	$(CC) $(CFLAGS) $(OBJS) $(LDFLAGS) $(LIBS) -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -MMD -MP -c $< -o $@

$(LIBFT):
	@printf "\033[1;33mMake libft\033[m\n"
	$(MAKE) -C $(LIBFT_DIR) --silent $(if $(DEBUG),DEBUG=1)

debug:
	@printf "\033[1;7;36m-> [DEBUG MODE] <-\033[m\n"
	$(MAKE) DEBUG=1

clean:
	@printf "\033[1;31mclean\033[m\n"
	rm -rf $(OBJ_DIR)
	@printf "\033[1;33mclean libft\033[m\n"
	$(MAKE) -C $(LIBFT_DIR) clean --silent

fclean: clean
	@printf "\033[1;31mfclean\033[m\n"
	rm -rf $(NAME)
	@printf "\033[1;33mfclean libft\033[m\n"
	$(MAKE) -C $(LIBFT_DIR) fclean --silent

re: fclean all

redebug: fclean debug

clone_tester:
	@git clone $(TESTER_REPO) $(TESTER_DIR)

test:
	./tester/aa_tester.sh

fclean_tester:
	rm -rf tester

-include $(DEPS)

.PHONY:	all bonus debug clean fclean re redebug clone_tester test fclean_tester
