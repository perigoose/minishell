NAME := minishell

SRC_DIR := src
OBJ_DIR := obj
LIBFT_DIR := libft
LIBFT := $(LIBFT_DIR)/libft.a

CFLAGS := -Wall -Wextra -Werror
CPPFLAGS := -Iinclude -I$(LIBFT_DIR)/include -MMD -MP  -std=c99 -D_POSIX_C_SOURCE=200809L
LDFLAGS := -L$(LIBFT_DIR)
LDLIBS := -lft -lreadline

# On macOS, libreadline is libedit: use GNU readline from Homebrew instead
ifeq ($(shell uname),Darwin)
	READLINE := $(shell brew --prefix readline)
	CPPFLAGS += -I$(READLINE)/include
	LDFLAGS += -L$(READLINE)/lib
endif

ifeq ($(DEBUG),1)
	CFLAGS += -g3
endif

# Quiet by default, `make V=1` prints full commands
ifeq ($(V),1)
	Q :=
else
	Q := @
endif

SRCS := $(sort $(shell find $(SRC_DIR) -name '*.c'))
OBJS := $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
DEPS := $(OBJS:.o=.d)
LIBFT_FLAGS := -C $(LIBFT_DIR) --no-print-directory LOG_PREFIX=$(LIBFT_DIR)/

all: $(NAME)

$(NAME): $(LIBFT) $(OBJS)
	@printf '  %-6s %s\n' LD $@
	$(Q)$(CC) $(LDFLAGS) $(OBJS) $(LDLIBS) -o $@

# Fetch libft before compiling: our sources include its headers
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(LIBFT_DIR)/Makefile
	@mkdir -p $(dir $@)
	@printf '  %-6s %s\n' CC $<
	$(Q)$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

$(LIBFT): $(LIBFT_DIR)/Makefile
	$(Q)$(MAKE) $(LIBFT_FLAGS)

# Fetch the libft submodule if missing
$(LIBFT_DIR)/Makefile:
	@printf '  %-6s %s\n' GIT $(LIBFT_DIR)
	$(Q)git submodule update --init --quiet $(LIBFT_DIR)

check: $(NAME)
	@./tests/tester.sh

clean:
	@printf '  %-6s %s\n' RM '$(OBJ_DIR) $(NAME)'
	$(Q)$(RM) -r $(OBJ_DIR) $(NAME)
	$(if $(wildcard $(LIBFT_DIR)/Makefile),$(Q)$(MAKE) $(LIBFT_FLAGS) clean)

-include $(DEPS)

.PHONY: all clean check
